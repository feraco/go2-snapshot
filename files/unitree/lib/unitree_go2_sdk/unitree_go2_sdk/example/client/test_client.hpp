#ifndef __UNITREE_CLIENT_HPP_
#define __UNITREE_CLIENT_HPP_

#include <unitree/robot/client/client.hpp>
#include "test_api.hpp"
#include <math.h>

typedef struct
{
  float t_from_start;
  float x;
  float y;
  float yaw;
  float vx;
  float vy;
  float vyaw;
} PathPoint;


namespace unitree
{
namespace robot
{



class TestClient : public Client
{
public:
    TestClient();
    ~TestClient();
    void Init();
    int32_t Trigger();
    int32_t Damp();
    int32_t BodyHeight(float height);
    int32_t FootRaiseHeight(float height);
    int32_t SpeedLevel(int level);
    int32_t Hello();
    int32_t Stretch();
    int32_t BalanceStand();
    int32_t StopMove();
    int32_t StandUp();
    int32_t StandDown();
    int32_t RecoveryStand();
    int32_t Euler(float roll, float pitch, float yaw);
    int32_t Move(float vx, float vy, float vyaw);
    int32_t Sit();
    int32_t RiseSit();
    int32_t SwitchGait(int d);
    int32_t TrajectoryFollow(std::vector<PathPoint> path);
    int32_t GetBodyHeight(float&);
    int32_t GetFootRaiseHeight(float&);
    int32_t GetSpeedLevel(int&);
    int32_t SwitchJoystick(bool flag);

};


}
}


#endif /* __UNITREE_CLIENT_HPP_ */
