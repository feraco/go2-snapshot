import asyncio
from sys import stdout
import tornado.ioloop
import tornado.web
import tornado.websocket
from functools import partial
import json
import threading
import string
import os
import glob

printable = set(string.printable)
ioLoop = tornado.ioloop.IOLoop.current()
cmdRunning = False
cmdText = ""

UPLOADSFOLDER = "/upgradePythonServer/uploads"
RECOVERFOLDER = "/upgradePythonServer/recover"


async def runCmd(cmd):
    global cmdRunning
    global cmdText
    if cmdRunning:
        return
    proc = await asyncio.create_subprocess_shell(
        cmd, stdout=asyncio.subprocess.PIPE, stderr=asyncio.subprocess.PIPE
    )
    cmdRunning = True
    cmdText = ""
    cmdRunningBroadcast()
    async def readPipe(pipe):
        global cmdText
        while True:
            out = await pipe.readline()
            if out == b"":
                break
            filter(lambda x: x in printable, out)
            data = out.decode("utf-8")
            cmdText = cmdText + data
            infoMsg = {"type": "msg", "topic": "upgrade/info", "data": data}
            for client in WebSocketHandler.clients:
                client.send_message(infoMsg)
    await asyncio.wait([readPipe(proc.stdout), readPipe(proc.stderr)], return_when= asyncio.FIRST_COMPLETED)
    cmdRunning = False
    cmdRunningBroadcast()

def lsFiles():
    fileList = list(map(lambda x: os.path.basename(x), glob.glob("/upgradePythonServer/uploads/*.zip*")))
    infoMsg = {"type": "msg", "topic": "upgrade/files", "data": fileList}
    for client in WebSocketHandler.clients:
        client.send_message(infoMsg)

def cmdRunningBroadcast():
    global cmdRunning
    infoMsg = {"type": "msg", "topic": "upgrade/running", "data": cmdRunning}
    for client in WebSocketHandler.clients:
        client.send_message(infoMsg)

def updateCmdText():
    global cmdRunning
    global cmdText
    if not cmdRunning: return
    infoMsg = {"type": "msg", "topic": "upgrade/info", "data": cmdText}
    for client in WebSocketHandler.clients:
        client.send_message(infoMsg)


MAX_STREAMED_SIZE = 6 * (1024**3)


@tornado.web.stream_request_body
class UploadHandler(tornado.web.RequestHandler):
    lastReq = None

    def initialize(self):
        self.meta = dict()
        self.receiver = self.get_receiver()

    def set_default_headers(self):
        self.set_header("Access-Control-Allow-Origin", "*")
        self.set_header("Access-Control-Allow-Headers", "x-requested-with")
        self.set_header("Access-Control-Allow-Methods", "POST, GET, PUT, OPTIONS")

    def prepare(self):
        self.request.connection.set_max_body_size(MAX_STREAMED_SIZE)

    def data_received(self, chunk):
        self.receiver(chunk)

    def get_receiver(self):
        uploadStarted = False
        SEPARATE = b"\r\n"

        def receiver(chunk):
            nonlocal uploadStarted
            if not uploadStarted:
                uploadStarted = True
                try:
                    UploadHandler.lastReq.fp.close()
                except Exception as ex:
                    print(str(ex))
                try:
                    UploadHandler.lastReq.finish()
                except:
                    pass
                UploadHandler.lastReq = self
                fileList = glob.glob(UPLOADSFOLDER + "/*.tmp")
                for filePath in fileList:
                    try:
                        os.remove(filePath)
                    except Exception as ex:
                        print(str(ex))
                split_chunk = chunk.split(SEPARATE)
                self.meta["boundary"] = SEPARATE + split_chunk[0] + b"--" + SEPARATE
                self.meta["header"] = SEPARATE.join(split_chunk[0:3])
                self.meta["header"] += SEPARATE * 2
                self.meta["filename"] = (
                    split_chunk[1].split(b"=")[-1].replace(b'"', b"").decode()
                )
                ext = os.path.splitext(self.meta["filename"])[1]
                if ext == ".zip":
                    chunk = chunk[len(self.meta["header"]) :]
                    self.meta["tmp_filename"] = self.meta["filename"] + ".tmp"
                    self.fp = open(
                        file=os.path.join(UPLOADSFOLDER, self.meta["tmp_filename"]),
                        mode="wb",
                    )
                    self.fp.write(chunk)
                else:
                    self.write_error(400)
            else:
                self.fp.write(chunk)
                lsFiles()

        return receiver

    def post(self, *args, **kwargs):
        self.meta["content_length"] = (
            int(self.request.headers.get("Content-Length"))
            - len(self.meta["header"])
            - len(self.meta["boundary"])
        )
        self.fp.seek(self.meta["content_length"], 0)
        self.fp.truncate()
        self.fp.close()
        os.rename(
            os.path.join(UPLOADSFOLDER, self.meta["tmp_filename"]),
            os.path.join(UPLOADSFOLDER, self.meta["filename"]),
        )
        self.finish("Upload Finished")
        lsFiles()

    def options(self):
        pass


class WebSocketHandler(tornado.websocket.WebSocketHandler):
    clients = set()

    def check_origin(self, origin):
        return True

    def __init__(self, application: tornado.web.Application, request, **kwargs) -> None:
        super().__init__(application, request, **kwargs)
        self._write_lock = threading.RLock()

    def open(self):
        connectMsg = {}
        connectMsg["type"] = "connected"
        connectMsg[
            "info"
        ] = "Connected to the update server. Unitree, rd_czk@unitree.com"
        self.write_message(connectMsg)
        WebSocketHandler.clients.add(self)
        lsFiles()
        cmdRunningBroadcast()
        updateCmdText()
    def on_message(self, message):
        try:
            jsonMsg = json.loads(message)
            assert "topic" in jsonMsg, "Topic is not defined in provided JSON."
            assert jsonMsg["type"] == "msg", "Only accept msg for update server."
            if jsonMsg["topic"] == "upgrade/ls":
                lsFiles()
            elif jsonMsg["topic"] == "upgrade/run":
                try:
                    filePath = os.path.join(UPLOADSFOLDER, jsonMsg["data"]["file"])
                    updatebash = """
                        cd /upgradePythonServer; rm -rf temp; mkdir temp; printf "\033[0;34m\033[1m[*]Unzip Update Files\033[0m\n";
                        sleep 1; unzip -q -o """ + filePath + """ -d temp; 
                        cd temp; printf "\033[0;34m\033[1m[*]Updating ...\033[0m\n"; rm -rf /unitree;
                        cp -r unitree /; cd /unitree/services; sh install.sh;
                        cp """ + filePath + """ """ + os.path.join(RECOVERFOLDER, "backup.zip") + """ """
                    ioLoop.add_callback(partial(runCmd, updatebash))
                except Exception as ex:
                    print(str(ex))
            elif jsonMsg["topic"] == "upgrade/recover":
                try:
                    filePath = os.path.join(RECOVERFOLDER, jsonMsg["data"]["file"])
                    updatebash = """
                        cd /upgradePythonServer; rm -rf temp; mkdir temp; printf "\033[0;34m\033[1m[*]Unzip Files\033[0m\n";
                        sleep 1; unzip -q -o """ + filePath + """ -d temp; 
                        cd temp; printf "\033[0;34m\033[1m[*]Recovering ...\033[0m\n"; rm -rf /unitree;
                        cp -r unitree /; cd /unitree/services; sh install.sh;"""
                    ioLoop.add_callback(partial(runCmd, updatebash))
                except Exception as ex:
                    print(str(ex))
            elif jsonMsg["topic"] == "upgrade/rm":
                if cmdRunning:
                    return
                try:
                    filePath = os.path.join(UPLOADSFOLDER, jsonMsg["data"]["file"])
                    os.remove(filePath)
                except Exception as ex:
                    print(str(ex))
                lsFiles()

        except Exception as ex:
            error = {}
            error["type"] = "error"
            error["errorType"] = type(ex).__name__
            error["errorInfo"] = str(ex)
            self.write_message(error)

    def on_close(self):
        WebSocketHandler.clients.remove(self)

    def send_message(self, message):
        global ioLoop
        with self._write_lock:
            ioLoop.add_callback(partial(self.prewrite_message, message, False))

    def prewrite_message(self, message, binary):
        try:
            with self._write_lock:
                future = self.write_message(message, binary)
                if future is None:
                    raise tornado.websocket.WebSocketClosedError
        except Exception as ex:
            print(str(ex))


def main():
    global ioLoop
    app = tornado.web.Application(
        [(r"/ws", WebSocketHandler),
        (r"/upload", UploadHandler),
        (r'/(.*)', tornado.web.StaticFileHandler, {'path': "/upgradePythonServer/dist", "default_filename": "index.html"})]
    )
    app.listen(80)
    ioLoop.start()


if __name__ == "__main__":
    main()
