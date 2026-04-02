#include <unitree/robot/server/server.hpp>
#include <unitree/common/time/sleep.hpp>
#include "test_api.hpp"

namespace unitree
{
namespace robot
{
namespace test
{
//TestServer
class TestServer : public Server
{
public:
    TestServer() : Server(TEST_SERVICE_NAME)
    {}

    ~TestServer()
    {}

    void Init()
    {
        /*set client api version*/
        SetApiVersion(TEST_API_VERSION);

        /*register Api Move*/
        UT_ROBOT_SERVER_REG_API_HANDLER_NO_LEASE(ROBOT_API_ID_TEST_MOVE, &TestServer::Move);

        /*register Api Stop*/
        UT_ROBOT_SERVER_REG_API_HANDLER_NO_LEASE(ROBOT_API_ID_TEST_STOP, &TestServer::Stop);
    }

    int32_t Move(const std::string& parameter, std::string& data)
    {
        std::cout << "Call Move ..." << std::endl;

        MoveParameter param;
        /*Serialize request parameter string to MoveParameter*/
        FromJsonString(parameter,param);

        /*Call the real request processing function*/
        return MoveImpl(param.vx, param.vy, param.vyaw);
    }

    int32_t Stop(const std::string& parameter, std::string& data)
    {
        std::cout << "Call Stop ..." << std::endl;

        /*Call the real request processing function*/
        return StopImpl();
    }

private:
    /* Api Move processing function*/
    int32_t MoveImpl(float vx, float vy, float vyaw)
    {
        std::cout << "MoveImpl#" << std::endl;
        std::cout << "VX:" << vx << std::endl;
        std::cout << "VY:" << vy << std::endl;
        std::cout << "VYAW:" << vyaw << std::endl;

        //sleep(1);

        return 0;
    }

    /* Api Stop request processing function*/
    int32_t StopImpl()
    {
        std::cout << "StopImpl#" << std::endl;
        return 0;
    }
};

}
}
}

int main()
{
    /*
     * Initilaize ChannelFactory with default domain id 0 and default cyclonedds.xml
     */
    unitree::robot::ChannelFactory::Instance()->Init(0);
    unitree::robot::test::TestServer ts;

    ts.Init();
    /*
     * Start service and priority request queue enabled. 
     */
    ts.Start(true);

    while (true)
    {
        sleep(10);
    }

    return 0;
}
