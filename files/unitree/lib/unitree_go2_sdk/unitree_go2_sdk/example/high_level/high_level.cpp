#include <unitree/robot/client/client.hpp>
#include "../client/test_api.hpp"
#include "../client/test_client.hpp"
#include <math.h>

// #include <sys/time.h>
// struct timeval tbegin_m;
// struct timeval tend_m;

int main()
{
  unitree::robot::ChannelFactory::Instance()->Init(0);

  unitree::robot::TestClient tc;
  tc.SetTimeout(10.0f);
  tc.Init();

  tc.WaitLeaseApplied();

    //Test Api
  int c = 0;
  while (true)
  {
    c++;
    
    int32_t ret;
    // unitree::common::Timer timer;

    // std::string serverApiVersion = tc.GetServerApiVersion();
    // std::cout << "GetServerApiVersion:" << serverApiVersion << ", cost:" << timer.Stop() << " (us)" << std::endl;

    // sleep(1);
    // timer.Restart();

    // ret = tc.Move(0.5, 0.0, 0.8);
    // std::cout << "Call Move ret:" << ret << ", cost:" << " (us)" << std::endl;

    
        //Get Api version of server, this is a build-in Api
    // if(c == 1000){
    //   // ret = tc.Hello();
    //   ret = tc.Stretch();
    //   std::cout << "Call Hello : " << ret << std::endl;
    // }
    // if(c == 2000){
    //   ret = tc.Hello();
    //   // ret = tc.Stretch();
    //   std::cout << "Call Hello : " << ret << std::endl;
    // }

    // sleep(1);
    // timer.Restart();

    // ret = tc.Stop();
    // std::cout << "Call Stop ret:" << ret << ", cost:" << timer.Stop() << " (us)" << std::endl;

    // if(c == 2000){
    //   ret = tc.Damp();
    //   std::cout << "Call Damp : " << ret << std::endl;
    // }

    // if(c == 2000){
    //   ret = tc.SwitchGait(2);
    //   std::cout << "Call gait : " << ret << std::endl;
    // }

    // if(c == 2000){
    //   ret = tc.StandUp();
    //   std::cout << "Call StandUp : " << ret << std::endl;
    // }
    // if(c == 3000){
    //   ret = tc.StandDown();
    //   std::cout << "Call StandDown : " << ret << std::endl;
    // }

    // sleep(1);



    // // if(c < 2000){
    // ret = tc.BalanceStand();
    // std::cout << "Call bal : " << ret << std::endl;
    // ret = tc.Euler(0.2, 0, 0);
    // std::cout << "Call eul : " << ret << std::endl;
    // // }
    // if(c == 1000){
    //   // ret = tc.StandUp();
    //   ret = tc.BodyHeight(-0.12);
    //   // std::cout << "Call StandUp : " << ret << std::endl;
    // }
    // if(c == 2000){
    //   ret = tc.BodyHeight(0.03);
    //   // ret = tc.StandDown();
    //   // std::cout << "Call StandDown : " << ret << std::endl;
    // }
    // if(c == 3000){
    //   ret = tc.BodyHeight(0.0);
    //   // ret = tc.StandUp();
    //   // std::cout << "Call StandUp : " << ret << std::endl;
    // }

    
    // if(c == 1000){
    //   ret = tc.SwitchGait(2);
    // }
    // if(c > 1100 && c < 1900){
    //   ret = tc.Move(0.4, 0.0, 0.4);
    // }
    // if(c == 1950){
    //   ret = tc.StopMove();
    // }
    // if(c == 2000){
    //   ret = tc.SwitchGait(3);
    // }
    // if(c > 2100 && c < 2900){
    //   ret = tc.Move(0.4, 0.0, 0.4);
    // }
    // if(c == 2950){
    //   ret = tc.StopMove();
    // }
    // if(c == 5000){
    //   ret = tc.SwitchGait(1);
    // }

    // if(c == 1000){
    //   ret = tc.SwitchGait(2);
    // }
    // if(c > 2000 && c < 3000){
    //   ret = tc.Move(0.4, 0.0, 0.4);
    // }
    // if(c == 4000){
    //   ret = tc.StopMove();
    // }

    // if(c == 10){
    //   ret = tc.Trigger();
    //   std::cout << "Call Trigger : " << ret << std::endl;
    // }

    // ret = tc.FootRaiseHeight(-0.06);
    // ret = tc.BodyHeight(-0.1);
    // ret = tc.SpeedLevel(-1);




    // float vx = 0.3;
    // float delta = 0.06;
    // float dt = 0.002;
    // static float count = 0;
    // count += dt;
    // std::vector<PathPoint> path;
    // for (int i=0; i<30; i++) {
    //   PathPoint p;
    //   float var = (count + i * delta);
    //   p.t_from_start = i * delta;
    //   p.x = vx * var;
    //   p.y = 0.6 * sin(M_PI * vx * var);
    //   p.yaw = 2*0.6 * vx * M_PI * cos(M_PI * vx * var);
    //   p.vx = vx;
    //   p.vy = (0.6 * sin(M_PI * vx * (count + (i+1) * delta)) - 0.6 * sin(M_PI * vx * (count + i * delta)))/(vx*delta);
    //   p.vyaw = (0.6 * vx * M_PI * cos(M_PI * vx * (count + (i+1) * delta)) - 0.6 * vx * M_PI * cos(M_PI * vx * (count + i * delta)))/(vx*delta);

    //   path.push_back(p);
    //   // printf("%f ", p.yaw);
    // }
    // // printf("\n");
    // ret = tc.TrajectoryFollow(path);
    // if(ret != 0){
    //   std::cout << "Call Path : " << ret << std::endl;
    // }

    // gettimeofday(&tend_m, NULL);
    // std::cout<<"loop: "<< ((tend_m.tv_sec-tbegin_m.tv_sec)*1000000+(tend_m.tv_usec-tbegin_m.tv_usec))/1000.0 <<std::endl;
    // tbegin_m = tend_m;


    // if(c == 10){
    //   ret = tc.BodyHeight(-0.12);
    // }
    // if(c == 1000){
    //   ret = tc.BodyHeight(0.03);
    // }
    // if(c == 2000){
    //   ret = tc.BodyHeight(0.0);
    // }
    // if(c == 3000){
    //   ret = tc.BodyHeight(0.03);
    // }
    // if(c == 4000){
    //   ret = tc.BodyHeight(0.0);
    // }
    // if(c == 5000){
    //   ret = tc.BodyHeight(0.03);
    // }
    // if(c == 6000){
    //   ret = tc.BodyHeight(0.0);
    // }

    // if(c == 10){
    //   ret = tc.BodyHeight(-0.12);
    // }
    // if(c == 1000){
    //   ret = tc.BodyHeight(0.0);
    // }
    // if(c == 2000){
    //   ret = tc.BodyHeight(0.03);
    // }
    // if(c == 3000){
    //   ret = tc.BodyHeight(0);
    // }
    // if(c == 4000){
    //   ret = tc.BodyHeight(-0.12);
    // }
    // if(c == 5000){
    //   ret = tc.BodyHeight(0.0);
    // }
    // if(c == 6000){
    //   ret = tc.BodyHeight(0.03);
    // }
    // if(c == 7000){
    //   ret = tc.BodyHeight(0.0);
    // }
    if(c == 1000){
      ret = tc.BodyHeight(-0.12);
    }
    float h = 0;
    ret = tc.GetBodyHeight(h);


    printf("%f\n", h);

    usleep(1000);
    // usleep(2000);
    // usleep(5000);
    // usleep(100000);
  }

    return 0;
}
