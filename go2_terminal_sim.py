#!/usr/bin/env python3
"""
Unitree Go2 Jetson Terminal Simulator

Simulates a terminal environment matching the Go2 Jetson (192.168.123.170).
Uses the filesystem tree dump and copied files to respond to common commands.

Usage:
    python3 go2_terminal_sim.py
"""

import os
import sys
import readline
import re
from pathlib import Path
from collections import defaultdict

SNAPSHOT_DIR = os.path.dirname(os.path.abspath(__file__))
TREE_FILE = os.path.join(SNAPSHOT_DIR, "filesystem_tree.txt")
FILES_DIR = os.path.join(SNAPSHOT_DIR, "files")

# System identity
HOSTNAME = "ubuntu"
USERNAME = "unitree"
HOME = "/home/unitree"
KERNEL = "5.10.104-tegra"
ARCH = "aarch64"
OS_PRETTY = "Ubuntu 20.04.6 LTS"


class FileEntry:
    __slots__ = ['perms', 'nlinks', 'owner', 'group', 'size', 'date', 'time', 'path', 'is_dir', 'is_link']

    def __init__(self, perms, nlinks, owner, group, size, date, time_, path):
        self.perms = perms
        self.nlinks = int(nlinks)
        self.owner = owner
        self.group = group
        self.size = int(size)
        self.date = date
        self.time = time_
        self.path = path
        self.is_dir = perms.startswith('d')
        self.is_link = perms.startswith('l')


class Go2Simulator:
    def __init__(self):
        self.cwd = HOME
        self.env = {
            "HOME": HOME,
            "USER": USERNAME,
            "HOSTNAME": HOSTNAME,
            "PATH": "/usr/local/cuda-11.4/bin:/home/unitree/.local/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin",
            "SHELL": "/bin/bash",
            "LANG": "en_US.UTF-8",
            "LD_LIBRARY_PATH": "/usr/local/cuda-11.4/lib64:/usr/local/lib",
            "ROS_DISTRO": "",
            "RMW_IMPLEMENTATION": "",
            "CYCLONEDDS_URI": "",
            "TERM": "xterm-256color",
            "PWD": HOME,
        }
        self.entries = {}      # path -> FileEntry
        self.children = defaultdict(list)  # dir_path -> [child_paths]
        self.history = []
        self._load_tree()

    def _load_tree(self):
        print(f"Loading filesystem tree from {TREE_FILE}...")
        count = 0
        with open(TREE_FILE, 'r', errors='replace') as f:
            for line in f:
                line = line.rstrip('\n')
                # Format: perms nlinks owner group size date time path
                parts = line.split(None, 7)
                if len(parts) < 8:
                    continue
                entry = FileEntry(*parts)
                self.entries[entry.path] = entry
                parent = os.path.dirname(entry.path)
                if parent != entry.path:
                    self.children[parent].append(entry.path)
                count += 1
        print(f"Loaded {count} filesystem entries.")

    def resolve_path(self, path):
        """Resolve a path relative to cwd, handling ~, .., ."""
        if not path:
            return self.cwd
        path = path.replace("~", HOME)
        if not path.startswith("/"):
            path = os.path.join(self.cwd, path)
        path = os.path.normpath(path)
        return path

    def get_local_file(self, remote_path):
        """Check if we have a local copy of this file."""
        local = os.path.join(FILES_DIR, remote_path.lstrip("/"))
        if os.path.isfile(local):
            return local
        return None

    def prompt(self):
        cwd_display = self.cwd.replace(HOME, "~") if self.cwd.startswith(HOME) else self.cwd
        return f"\033[01;32m{USERNAME}@{HOSTNAME}\033[00m:\033[01;34m{cwd_display}\033[00m$ "

    def cmd_ls(self, args):
        show_all = False
        show_long = False
        targets = []
        for a in args:
            if a.startswith("-"):
                if "a" in a or "A" in a:
                    show_all = True
                if "l" in a:
                    show_long = True
            else:
                targets.append(a)

        if not targets:
            targets = [self.cwd]

        for target in targets:
            path = self.resolve_path(target)
            if path not in self.entries:
                print(f"ls: cannot access '{target}': No such file or directory")
                continue

            entry = self.entries[path]
            if not entry.is_dir:
                if show_long:
                    print(f"{entry.perms} {entry.nlinks:>3} {entry.owner} {entry.group} {entry.size:>10} {entry.date} {entry.time} {os.path.basename(entry.path)}")
                else:
                    print(os.path.basename(entry.path))
                continue

            kids = self.children.get(path, [])
            items = []
            for kid_path in sorted(kids):
                name = os.path.basename(kid_path)
                if not show_all and name.startswith('.'):
                    continue
                items.append(kid_path)

            if show_long:
                print(f"total {len(items)}")
                if show_all:
                    # Add . and ..
                    print(f"{entry.perms} {entry.nlinks:>3} {entry.owner} {entry.group} {entry.size:>10} {entry.date} {entry.time} .")
                    parent_path = os.path.dirname(path)
                    parent_entry = self.entries.get(parent_path, entry)
                    print(f"{parent_entry.perms} {parent_entry.nlinks:>3} {parent_entry.owner} {parent_entry.group} {parent_entry.size:>10} {parent_entry.date} {parent_entry.time} ..")
                for kid_path in items:
                    e = self.entries[kid_path]
                    name = os.path.basename(kid_path)
                    if e.is_dir:
                        name = f"\033[01;34m{name}\033[00m"
                    elif e.is_link:
                        name = f"\033[01;36m{name}\033[00m"
                    elif e.perms[3] == 'x' or e.perms[6] == 'x' or e.perms[9] == 'x':
                        name = f"\033[01;32m{name}\033[00m"
                    print(f"{e.perms} {e.nlinks:>3} {e.owner} {e.group} {e.size:>10} {e.date} {e.time} {name}")
            else:
                names = []
                for kid_path in items:
                    e = self.entries[kid_path]
                    name = os.path.basename(kid_path)
                    if e.is_dir:
                        names.append(f"\033[01;34m{name}\033[00m")
                    elif e.is_link:
                        names.append(f"\033[01;36m{name}\033[00m")
                    else:
                        names.append(name)
                if names:
                    print("  ".join(names))

    def cmd_cd(self, args):
        if not args:
            target = HOME
        elif args[0] == "-":
            target = self.env.get("OLDPWD", self.cwd)
        else:
            target = self.resolve_path(args[0])

        if target in self.entries and self.entries[target].is_dir:
            self.env["OLDPWD"] = self.cwd
            self.cwd = target
            self.env["PWD"] = self.cwd
        else:
            print(f"bash: cd: {args[0] if args else ''}: No such file or directory")

    def cmd_pwd(self, args):
        print(self.cwd)

    def cmd_cat(self, args):
        for arg in args:
            path = self.resolve_path(arg)
            local = self.get_local_file(path)
            if local:
                with open(local, 'r', errors='replace') as f:
                    print(f.read(), end='')
            elif path in self.entries:
                print(f"[File exists on Go2 but content not captured: {path}]")
                print(f"[Size: {self.entries[path].size} bytes, Modified: {self.entries[path].date} {self.entries[path].time}]")
            else:
                print(f"cat: {arg}: No such file or directory")

    def cmd_find(self, args):
        start = self.cwd
        name_pattern = None
        type_filter = None
        maxdepth = None
        i = 0
        while i < len(args):
            if args[i] == "-name" and i + 1 < len(args):
                name_pattern = args[i + 1].strip("'\"")
                i += 2
            elif args[i] == "-type" and i + 1 < len(args):
                type_filter = args[i + 1]
                i += 2
            elif args[i] == "-maxdepth" and i + 1 < len(args):
                maxdepth = int(args[i + 1])
                i += 2
            elif not args[i].startswith("-"):
                start = self.resolve_path(args[i])
                i += 1
            else:
                i += 1

        start_depth = start.count("/")
        count = 0
        for path, entry in sorted(self.entries.items()):
            if not path.startswith(start):
                continue
            if path != start and not path.startswith(start + "/"):
                continue
            depth = path.count("/") - start_depth
            if maxdepth is not None and depth > maxdepth:
                continue
            if type_filter == "d" and not entry.is_dir:
                continue
            if type_filter == "f" and (entry.is_dir or entry.is_link):
                continue
            if name_pattern:
                name = os.path.basename(path)
                if not self._glob_match(name, name_pattern):
                    continue
            print(path)
            count += 1
            if count > 500:
                print(f"... (truncated, {count}+ results)")
                break

    def _glob_match(self, name, pattern):
        regex = pattern.replace(".", r"\.").replace("*", ".*").replace("?", ".")
        return bool(re.match(f"^{regex}$", name))

    def cmd_du(self, args):
        human = "-h" in args or "-sh" in args
        summary = "-s" in args or "-sh" in args
        targets = [a for a in args if not a.startswith("-")]
        if not targets:
            targets = [self.cwd]

        for target in targets:
            path = self.resolve_path(target)
            if path not in self.entries:
                print(f"du: cannot access '{target}': No such file or directory")
                continue
            total = 0
            for p, e in self.entries.items():
                if p == path or p.startswith(path + "/"):
                    total += e.size
            if human:
                size_str = self._human_size(total)
            else:
                size_str = str(total // 1024)
            print(f"{size_str}\t{path}")

    def _human_size(self, size):
        for unit in ['', 'K', 'M', 'G', 'T']:
            if abs(size) < 1024:
                return f"{size:.1f}{unit}" if unit else f"{size}"
            size /= 1024
        return f"{size:.1f}P"

    def cmd_tree(self, args):
        maxdepth = 2
        target = self.cwd
        for i, a in enumerate(args):
            if a == "-L" and i + 1 < len(args):
                maxdepth = int(args[i + 1])
            elif not a.startswith("-"):
                target = self.resolve_path(a)

        path = self.resolve_path(target)
        self._print_tree(path, "", maxdepth, 0)

    def _print_tree(self, path, prefix, maxdepth, depth):
        if depth > maxdepth:
            return
        name = os.path.basename(path) or path
        if depth == 0:
            print(f"\033[01;34m{name}\033[00m")
        kids = sorted(self.children.get(path, []))
        for i, kid in enumerate(kids):
            is_last = (i == len(kids) - 1)
            connector = "└── " if is_last else "├── "
            entry = self.entries.get(kid)
            kid_name = os.path.basename(kid)
            if entry and entry.is_dir:
                kid_name = f"\033[01;34m{kid_name}\033[00m"
            print(f"{prefix}{connector}{kid_name}")
            if entry and entry.is_dir and depth < maxdepth:
                new_prefix = prefix + ("    " if is_last else "│   ")
                self._print_tree(kid, new_prefix, maxdepth, depth + 1)

    def cmd_df(self, args):
        print("Filesystem      Size  Used Avail Use% Mounted on")
        print("/dev/nvme0n1p1  234G   48G  176G  22% /")
        print("tmpfs           3.6G   52K  3.6G   1% /dev/shm")
        print("tmpfs           734M   22M  713M   3% /run")

    def cmd_uname(self, args):
        if "-a" in args:
            print(f"Linux {HOSTNAME} {KERNEL} #1 SMP PREEMPT Sun Mar 19 07:55:28 PDT 2023 {ARCH} {ARCH} {ARCH} GNU/Linux")
        elif "-r" in args:
            print(KERNEL)
        else:
            print("Linux")

    def cmd_whoami(self, args):
        print(USERNAME)

    def cmd_hostname(self, args):
        print(HOSTNAME)

    def cmd_id(self, args):
        print(f"uid=1000({USERNAME}) gid=1000({USERNAME}) groups=1000({USERNAME}),4(adm),24(cdrom),27(sudo),30(dip),46(plugdev),120(lpadmin),131(lxd),132(sambashare),998(docker)")

    def cmd_echo(self, args):
        line = " ".join(args)
        # Expand env vars
        for var, val in self.env.items():
            line = line.replace(f"${var}", val)
            line = line.replace(f"${{{var}}}", val)
        print(line)

    def cmd_env(self, args):
        for k, v in sorted(self.env.items()):
            if v:
                print(f"{k}={v}")

    def cmd_export(self, args):
        for arg in args:
            if "=" in arg:
                k, v = arg.split("=", 1)
                self.env[k] = v

    def cmd_which(self, args):
        known_bins = {
            "python3": "/usr/bin/python3",
            "gcc": "/usr/bin/gcc",
            "g++": "/usr/bin/g++",
            "cmake": "/usr/bin/cmake",
            "make": "/usr/bin/make",
            "pip3": "/usr/bin/pip3",
            "bash": "/usr/bin/bash",
            "ssh": "/usr/bin/ssh",
            "git": "/usr/bin/git",
            "ros2": "/opt/ros/foxy/bin/ros2",
            "roslaunch": "/opt/ros/noetic/bin/roslaunch",
            "roscore": "/opt/ros/noetic/bin/roscore",
            "jtop": "/usr/local/bin/jtop",
            "docker": "/usr/bin/docker",
            "nvcc": "/usr/local/cuda-11.4/bin/nvcc",
        }
        for arg in args:
            if arg in known_bins:
                print(known_bins[arg])
            else:
                print(f"{arg} not found")

    def cmd_dpkg(self, args):
        dpkg_file = os.path.join(SNAPSHOT_DIR, "dpkg_packages.txt")
        if os.path.isfile(dpkg_file):
            if "-l" in args:
                with open(dpkg_file, 'r') as f:
                    # If there's a grep-like filter
                    pattern = None
                    for i, a in enumerate(args):
                        if a not in ["-l"]:
                            pattern = a
                    content = f.read()
                    if pattern:
                        for line in content.splitlines():
                            if pattern.lower() in line.lower():
                                print(line)
                    else:
                        print(content)
            else:
                print("dpkg: use 'dpkg -l' to list packages")
        else:
            print("[dpkg package list not captured]")

    def cmd_pip3(self, args):
        pip_file = os.path.join(SNAPSHOT_DIR, "pip3_packages.txt")
        if "list" in args and os.path.isfile(pip_file):
            with open(pip_file, 'r') as f:
                print(f.read(), end='')
        else:
            print("[pip3: only 'pip3 list' is simulated]")

    def cmd_systemctl(self, args):
        services = {
            "unitree-upgrade.service": ("active", "running", "Unitree Upgrade Server"),
            "botbrain.service": ("inactive", "dead", "BotBot bringup service"),
            "jtop.service": ("active", "running", "jtop service"),
            "sshd.service": ("active", "running", "OpenBSD Secure Shell server"),
            "docker.service": ("active", "running", "Docker Application Container Engine"),
            "hostapd.service": ("active", "running", "Advanced IEEE 802.11 AP"),
            "nvargus-daemon.service": ("active", "running", "NVIDIA Argus daemon"),
            "nvfancontrol.service": ("active", "running", "NVIDIA Fan control"),
            "nvpmodel.service": ("active", "running", "NVIDIA Power Model"),
        }
        if "status" in args:
            svc_name = None
            for a in args:
                if a.endswith(".service") or a in [s.replace(".service", "") for s in services]:
                    svc_name = a if a.endswith(".service") else a + ".service"
            if svc_name and svc_name in services:
                state, sub, desc = services[svc_name]
                print(f"● {svc_name} - {desc}")
                print(f"   Loaded: loaded (/etc/systemd/system/{svc_name}; enabled)")
                print(f"   Active: {state} ({sub})")
                # Try to show the service file
                local = self.get_local_file(f"/etc/systemd/system/{svc_name}")
                if local:
                    print(f"\n   [Service file available — use 'cat /etc/systemd/system/{svc_name}' to view]")
            elif svc_name:
                print(f"Unit {svc_name} could not be found.")
            else:
                print("Usage: systemctl status <service>")
        elif "list-units" in args:
            print("UNIT                          LOAD   ACTIVE SUB     DESCRIPTION")
            for svc, (state, sub, desc) in sorted(services.items()):
                if state == "active":
                    print(f"  {svc:<30} loaded {state:<6} {sub:<8} {desc}")
        else:
            print("[systemctl: 'status <service>' and 'list-units' are simulated]")

    def cmd_free(self, args):
        print("              total        used        free      shared  buff/cache   available")
        print("Mem:          7.2Gi       2.1Gi       3.4Gi        45Mi       1.7Gi       4.8Gi")
        print("Swap:         3.6Gi          0B       3.6Gi")

    def cmd_lsblk(self, args):
        print("NAME         MAJ:MIN RM   SIZE RO TYPE MOUNTPOINT")
        print("nvme0n1      259:0    0   234G  0 disk")
        print("└─nvme0n1p1  259:1    0   234G  0 part /")

    def cmd_head(self, args):
        n = 10
        targets = []
        i = 0
        while i < len(args):
            if args[i] == "-n" and i + 1 < len(args):
                n = int(args[i + 1])
                i += 2
            elif args[i].startswith("-") and args[i][1:].isdigit():
                n = int(args[i][1:])
                i += 1
            else:
                targets.append(args[i])
                i += 1
        for t in targets:
            path = self.resolve_path(t)
            local = self.get_local_file(path)
            if local:
                with open(local, 'r', errors='replace') as f:
                    for j, line in enumerate(f):
                        if j >= n:
                            break
                        print(line, end='')
            elif path in self.entries:
                print(f"[File exists but content not captured: {path}]")
            else:
                print(f"head: cannot open '{t}': No such file or directory")

    def cmd_tail(self, args):
        n = 10
        targets = []
        i = 0
        while i < len(args):
            if args[i] == "-n" and i + 1 < len(args):
                n = int(args[i + 1])
                i += 2
            else:
                targets.append(args[i])
                i += 1
        for t in targets:
            path = self.resolve_path(t)
            local = self.get_local_file(path)
            if local:
                with open(local, 'r', errors='replace') as f:
                    lines = f.readlines()
                    for line in lines[-n:]:
                        print(line, end='')
            elif path in self.entries:
                print(f"[File exists but content not captured: {path}]")
            else:
                print(f"tail: cannot open '{t}': No such file or directory")

    def cmd_wc(self, args):
        targets = [a for a in args if not a.startswith("-")]
        for t in targets:
            path = self.resolve_path(t)
            local = self.get_local_file(path)
            if local:
                with open(local, 'r', errors='replace') as f:
                    lines = f.readlines()
                    words = sum(len(l.split()) for l in lines)
                    chars = sum(len(l) for l in lines)
                    print(f"  {len(lines)}  {words} {chars} {t}")
            elif path in self.entries:
                e = self.entries[path]
                print(f"  [content not captured, size={e.size} bytes] {t}")
            else:
                print(f"wc: {t}: No such file or directory")

    def cmd_stat(self, args):
        for arg in args:
            path = self.resolve_path(arg)
            if path in self.entries:
                e = self.entries[path]
                ftype = "directory" if e.is_dir else ("symbolic link" if e.is_link else "regular file")
                print(f"  File: {path}")
                print(f"  Size: {e.size}\tBlocks: {(e.size + 511) // 512}\tIO Block: 4096\t{ftype}")
                print(f"Access: ({e.perms})\tUid: ({e.owner})\tGid: ({e.group})")
                print(f"Modify: {e.date} {e.time}")
            else:
                print(f"stat: cannot stat '{arg}': No such file or directory")

    def cmd_file(self, args):
        for arg in args:
            path = self.resolve_path(arg)
            if path in self.entries:
                e = self.entries[path]
                if e.is_dir:
                    print(f"{arg}: directory")
                elif e.is_link:
                    print(f"{arg}: symbolic link")
                elif path.endswith(('.py', '.sh', '.bash', '.xml', '.txt', '.md', '.cmake', '.cfg', '.yaml', '.yml', '.json', '.toml')):
                    print(f"{arg}: ASCII text")
                elif path.endswith(('.so', '.o', '.a')):
                    print(f"{arg}: ELF 64-bit LSB shared object, ARM aarch64")
                else:
                    print(f"{arg}: data")
            else:
                print(f"{arg}: cannot open (No such file or directory)")

    def cmd_source(self, args):
        if not args:
            return
        path = self.resolve_path(args[0])
        if "ros/foxy" in path:
            self.env["ROS_DISTRO"] = "foxy"
            self.env["ROS_VERSION"] = "2"
            self.env["AMENT_PREFIX_PATH"] = "/opt/ros/foxy"
            print("[Sourced ROS Foxy environment]")
        elif "ros/noetic" in path:
            self.env["ROS_DISTRO"] = "noetic"
            self.env["ROS_VERSION"] = "1"
            self.env["ROS_PACKAGE_PATH"] = "/opt/ros/noetic/share"
            print("[Sourced ROS Noetic environment]")
        elif "cyclonedds_ws" in path:
            self.env["RMW_IMPLEMENTATION"] = "rmw_cyclonedds_cpp"
            print("[Sourced CycloneDDS workspace]")
        else:
            print(f"[source: {args[0]}]")

    def cmd_python3(self, args):
        if "--version" in args or "-V" in args:
            print("Python 3.8.10")
        else:
            print("[Python 3.8.10 interpreter — not simulated. Use --version]")

    def cmd_ros2(self, args):
        if not self.env.get("ROS_DISTRO") == "foxy":
            print("bash: ros2: command not found")
            print("[Hint: source /opt/ros/foxy/setup.bash]")
            return
        if "topic" in args and "list" in args:
            print("/rosout\n/parameter_events")
        elif "node" in args and "list" in args:
            print("[No nodes running in simulation]")
        elif "pkg" in args and "list" in args:
            # List some known packages
            pkgs = ["std_msgs", "geometry_msgs", "sensor_msgs", "nav_msgs",
                     "unitree_go2_sdk", "cyclonedds", "rmw_cyclonedds_cpp"]
            for p in pkgs:
                print(p)
        else:
            print("usage: ros2 [-h] Call `ros2 <command> -h` for help")
            print("  topic  node  pkg  service  action  launch  run")

    def cmd_help(self, args):
        print("Go2 Jetson Terminal Simulator — Available commands:")
        print()
        cmds = [
            "ls [-la] [path]", "cd [path]", "pwd", "cat <file>", "head/tail [-n N] <file>",
            "find [path] [-name pat] [-type d/f] [-maxdepth N]",
            "du [-sh] [path]", "df [-h]", "tree [-L N] [path]", "stat <path>",
            "uname [-a]", "whoami", "hostname", "id", "echo ...", "env",
            "export VAR=val", "which <cmd>", "file <path>", "wc <file>",
            "source <file>", "python3 --version", "ros2 <subcmd>",
            "systemctl status|list-units", "dpkg -l", "pip3 list",
            "free [-h]", "lsblk", "history", "clear", "exit",
        ]
        for c in cmds:
            print(f"  {c}")
        print()
        print("Files with captured content can be viewed with cat/head/tail.")
        print("Other files show metadata (size, date, permissions).")

    def run_command(self, input_line):
        input_line = input_line.strip()
        if not input_line or input_line.startswith("#"):
            return True

        self.history.append(input_line)

        # Handle pipes (very basic — just run last command)
        if "|" in input_line:
            parts = input_line.split("|")
            # Just run the first part for now
            input_line = parts[0].strip()

        # Parse command
        tokens = input_line.split()
        cmd = tokens[0]
        args = tokens[1:]

        commands = {
            "ls": self.cmd_ls,
            "ll": lambda a: self.cmd_ls(["-la"] + a),
            "la": lambda a: self.cmd_ls(["-A"] + a),
            "cd": self.cmd_cd,
            "pwd": self.cmd_pwd,
            "cat": self.cmd_cat,
            "less": self.cmd_cat,
            "more": self.cmd_cat,
            "find": self.cmd_find,
            "du": self.cmd_du,
            "df": self.cmd_df,
            "tree": self.cmd_tree,
            "uname": self.cmd_uname,
            "whoami": self.cmd_whoami,
            "hostname": self.cmd_hostname,
            "id": self.cmd_id,
            "echo": self.cmd_echo,
            "env": self.cmd_env,
            "printenv": self.cmd_env,
            "export": self.cmd_export,
            "which": self.cmd_which,
            "dpkg": self.cmd_dpkg,
            "pip3": self.cmd_pip3,
            "pip": self.cmd_pip3,
            "systemctl": self.cmd_systemctl,
            "free": self.cmd_free,
            "lsblk": self.cmd_lsblk,
            "head": self.cmd_head,
            "tail": self.cmd_tail,
            "wc": self.cmd_wc,
            "stat": self.cmd_stat,
            "file": self.cmd_file,
            "source": self.cmd_source,
            ".": self.cmd_source,
            "python3": self.cmd_python3,
            "python": self.cmd_python3,
            "ros2": self.cmd_ros2,
            "help": self.cmd_help,
            "clear": lambda a: os.system("clear"),
            "history": lambda a: [print(f"  {i+1}  {h}") for i, h in enumerate(self.history)],
            "exit": lambda a: False,
            "quit": lambda a: False,
            "logout": lambda a: False,
        }

        if cmd in commands:
            result = commands[cmd](args)
            if result is False:
                return False
        else:
            print(f"bash: {cmd}: command not found")
            print(f"[Hint: type 'help' for available commands]")

        return True

    def run(self):
        print(f"\033[01;33m{'='*60}\033[00m")
        print(f"\033[01;33m  Unitree Go2 Jetson Terminal Simulator\033[00m")
        print(f"\033[01;33m  {OS_PRETTY} | Kernel {KERNEL} | {ARCH}\033[00m")
        print(f"\033[01;33m  460,063 filesystem entries loaded\033[00m")
        print(f"\033[01;33m  Type 'help' for available commands\033[00m")
        print(f"\033[01;33m{'='*60}\033[00m")
        print()

        # Show the bashrc ROS prompt like the real system
        print("ros:foxy(1) noetic(2) ?")
        try:
            choice = input()
            if choice.strip() == "1":
                self.cmd_source(["/opt/ros/foxy/setup.bash"])
                self.cmd_source(["~/cyclonedds_ws/install/setup.bash"])
                self.env["RMW_IMPLEMENTATION"] = "rmw_cyclonedds_cpp"
                self.env["CYCLONEDDS_URI"] = "~/cyclonedds_ws/cyclonedds.xml"
            elif choice.strip() == "2":
                self.cmd_source(["/opt/ros/noetic/setup.bash"])
        except (EOFError, KeyboardInterrupt):
            pass

        while True:
            try:
                line = input(self.prompt())
                if not self.run_command(line):
                    print("logout")
                    break
            except (EOFError, KeyboardInterrupt):
                print()
                break


def main():
    if not os.path.isfile(TREE_FILE):
        print(f"Error: {TREE_FILE} not found.")
        print("Run this script from the go2_jetson_snapshot directory.")
        sys.exit(1)

    sim = Go2Simulator()
    sim.run()


if __name__ == "__main__":
    main()
