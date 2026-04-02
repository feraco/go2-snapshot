#include <unitree/robot/client/client.hpp>
#include "../client/test_api.hpp"
#include "../client/test_client.hpp"
#include "loop.h"
#include <math.h>
#include <boost/bind.hpp>

// #include <sys/time.h>
// struct timeval tbegin_m;
// struct timeval tend_m;

using namespace UNITREE_LEGGED_SDK;

class Custom
{
public:
  Custom() {}
  void control();

  unitree::robot::TestClient tc;

  int c = 0;
  float dt = 0.002; // 0.001~0.01
};

void Custom::control()
{
    c++;
    
    int32_t ret;
    // std::string serverApiVersion = tc.GetServerApiVersion();
    // std::cout << "GetServerApiVersion:" << serverApiVersion << ", cost:" << timer.Stop() << " (us)" << std::endl;

    float vx = 0.3;
    float delta = 0.06;
    // float dt = 0.002;
    static float count = 0;
    count += dt;
    std::vector<PathPoint> path;
    for (int i=0; i<30; i++) {
      PathPoint p;
      float var = (count + i * delta);
      p.t_from_start = i * delta;
      p.x = vx * var;
      p.y = 0.6 * sin(M_PI * vx * var);
      p.yaw = 2*0.6 * vx * M_PI * cos(M_PI * vx * var);
      p.vx = vx;
      // p.vy = (0.6 * sin(M_PI * vx * (count + (i+1) * delta)) - 0.6 * sin(M_PI * vx * (count + i * delta)))/(vx*delta);
      // p.vyaw = (0.6 * vx * M_PI * cos(M_PI * vx * (count + (i+1) * delta)) - 0.6 * vx * M_PI * cos(M_PI * vx * (count + i * delta)))/(vx*delta);
      p.vy = M_PI * vx * (0.6 * cos(M_PI * vx * var));
      p.vyaw = - M_PI * vx*2*0.6 * vx * M_PI * sin(M_PI * vx * var);
      path.push_back(p);
    }

    ret = tc.TrajectoryFollow(path);
    if(ret != 0){
      std::cout << "Call Path : " << ret << std::endl;
    }

    // gettimeofday(&tend_m, NULL);
    // std::cout<<"loop: "<< ((tend_m.tv_sec-tbegin_m.tv_sec)*1000000+(tend_m.tv_usec-tbegin_m.tv_usec))/1000.0 <<std::endl;
    // tbegin_m = tend_m;

    printf("%d\n", c);

}

int main()
{
  unitree::robot::ChannelFactory::Instance()->Init(0);
  Custom custom;
  custom.tc.SetTimeout(10.0f);
  custom.tc.Init();
  custom.tc.WaitLeaseApplied();

  LoopFunc loop_control("control_loop", custom.dt, boost::bind(&Custom::control, &custom));

  loop_control.start();

  while (1) {
    sleep(10);
  };

  return 0;
}
