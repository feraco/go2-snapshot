#include <unitree/robot/client/client.hpp>
#include "test_api.hpp"
#include "test_client.hpp"
#include <math.h>

namespace unitree
{
namespace robot
{


    /*
     * Declare TestClient with name "test" and lease is enabled.
     */
    TestClient::TestClient() : Client(SPORT_SERVICE_NAME, true)
    // TestClient::TestClient() : Client(SPORT_SERVICE_NAME, false)   // no lease
    {}

    TestClient::~TestClient()
    {}

    void TestClient::Init()
    {
      /*set api version*/
      SetApiVersion(SPORT_API_VERSION);

      /*register Api*/
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_DAMP);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_BALANCESTAND);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_STOPMOVE);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_STANDUP);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_STANDDOWN);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_RECOVERYSTAND);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_EULER);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_MOVE);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_SIT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_RISESIT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_SWITCHGAIT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_TRIGGER);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_BODYHEIGHT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_FOOTRAISEHEIGHT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_SPEEDLEVEL);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_HELLO);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_STRETCH);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_TRAJECTORYFOLLOW);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_CONTINUOUSGAIT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_CONTENT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_WALLOW);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_DANCE1);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_DANCE2);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_GETBODYHEIGHT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_GETFOOTRAISEHEIGHT);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_GETSPEEDLEVEL);
      UT_ROBOT_CLIENT_REG_API_NO_PROI(SPORT_API_ID_SWITCHJOYSTICK);

        /*Other initialized*/
    }

    int32_t TestClient::Trigger()
    {
      std::string parameter, data;
      return Call(SPORT_API_ID_TRIGGER, parameter, data);
    }

    int32_t TestClient::Damp()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_DAMP, parameter, data);
    }

    int32_t TestClient::BodyHeight(float height)
    {
        ParameterFloat param;

        param.data = height;
        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_BODYHEIGHT, parameter, data);
    }

    int32_t TestClient::GetBodyHeight(float& height)
    {
        std::string parameter, data;
        int32_t ret = Call(SPORT_API_ID_GETBODYHEIGHT, parameter, data);

        ParameterFloat v;
        FromJsonString(data, v);
        height = v.data;

        return ret;
    }

    int32_t TestClient::FootRaiseHeight(float height)
    {
        ParameterFloat param;

        param.data = height;
        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_FOOTRAISEHEIGHT, parameter, data);
    }

    int32_t TestClient::GetFootRaiseHeight(float& height)
    {
        std::string parameter, data;
        int32_t ret = Call(SPORT_API_ID_GETFOOTRAISEHEIGHT, parameter, data);

        ParameterFloat v;
        FromJsonString(data, v);
        height = v.data;

        return ret;
    }

    int32_t TestClient::SpeedLevel(int level)
    {
        ParameterInt param;

        param.data = level;
        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_SPEEDLEVEL, parameter, data);
    }

    int32_t TestClient::GetSpeedLevel(int& level)
    {
        std::string parameter, data;
        int32_t ret = Call(SPORT_API_ID_GETSPEEDLEVEL, parameter, data);

        ParameterInt v;
        FromJsonString(data, v);
        level = v.data;

        return ret;
    }

    int32_t TestClient::Hello()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_HELLO, parameter, data);
    }

    int32_t TestClient::Sit()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_SIT, parameter, data);
    }

    int32_t TestClient::RiseSit()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_RISESIT, parameter, data);
    }

    int32_t TestClient::Stretch()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_STRETCH, parameter, data);
    }

    int32_t TestClient::BalanceStand()
    {
      std::string parameter, data;
      return Call(SPORT_API_ID_BALANCESTAND, parameter, data);
    }

    int32_t TestClient::StopMove()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_STOPMOVE, parameter, data);
    }

    int32_t TestClient::StandUp()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_STANDUP, parameter, data);
    }

    int32_t TestClient::StandDown()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_STANDDOWN, parameter, data);
    }

    int32_t TestClient::RecoveryStand()
    {
        std::string parameter, data;
        return Call(SPORT_API_ID_RECOVERYSTAND, parameter, data);
    }

    int32_t TestClient::Euler(float roll, float pitch, float yaw)
    {
        ParameterVec3 param;

        param.x = roll;
        param.y = pitch;
        param.z = yaw;

        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_EULER, parameter, data);
    }

    int32_t TestClient::Move(float vx, float vy, float vyaw)
    {
        ParameterVec3 param;

        param.x = vx;
        param.y = vy;
        param.z = vyaw;

        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_MOVE, parameter, data);
    }

    int32_t TestClient::SwitchJoystick(bool flag)
    {
        ParameterBool param;

        param.flag = flag;

        std::string parameter = common::ToJsonString(param);
        std::string data;

        return Call(SPORT_API_ID_SWITCHJOYSTICK, parameter, data);
    }

    // int32_t TestClient::SwitchVision(bool flag)
    // {
    //     ParameterBool param;

    //     param.flag = flag;

    //     std::string parameter = common::ToJsonString(param);
    //     std::string data;

    //     return Call(SPORT_API_ID_SWITCHVISION, parameter, data);
    // }

    int32_t TestClient::SwitchGait(int d)
    {
        ParameterInt param;

        param.data = d;

        //Convert MoveParameter to json-style string
        std::string parameter = common::ToJsonString(param);
        std::string data;

        //Do api call
        return Call(SPORT_API_ID_SWITCHGAIT, parameter, data);
    }

    int32_t TestClient::TrajectoryFollow(std::vector<PathPoint> path)
    {
        std::vector<ParameterPathPoint> param;

        size_t i, size = path.size();
        if(size != 30) {
          return -3;  // size error
        }
        for (i=0; i<size; i++) {
          // if(i > 0) {
          //   if(param[i].t_from_start <= param[i-1].t_from_start) {
          //     return -4;  // time error
          //   }
          // }
          ParameterPathPoint p;
          p.t_from_start = path[i].t_from_start;
          p.x = path[i].x;
          p.y = path[i].y;
          p.yaw = path[i].yaw;
          p.vx = path[i].vx;
          p.vy = path[i].vy;
          p.vyaw = path[i].vyaw;

          param.push_back(p);
        }

        std::string parameter = common::ToJsonString(param);
        std::string data;

        // return Call(SPORT_API_ID_TRAJECTORYFOLLOW, parameter, data);
        return Call(SPORT_API_ID_TRAJECTORYFOLLOW, parameter);
    }
    



}
}

