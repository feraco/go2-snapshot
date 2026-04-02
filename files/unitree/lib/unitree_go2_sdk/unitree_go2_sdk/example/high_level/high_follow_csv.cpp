#include <unitree/robot/client/client.hpp>
#include "../client/test_api.hpp"
#include "../client/test_client.hpp"
#include "loop.h"
#include <math.h>
#include <boost/bind.hpp>

using namespace UNITREE_LEGGED_SDK;

// #include <sys/time.h>
// struct timeval tbegin_m;
// struct timeval tend_m;

struct robState {
  float time;
  float x;
  float y;
  float yaw;
  float vx;
  float vy;
  float w;
};

int getFileLine(const char* filename) {
  FILE* fd;
  int count = 0;
  if (fd = fopen(filename, "r")) {
    while (!feof(fd)) {
      if ('\n' == fgetc(fd)) {
        count++;
      }
    }
  }
  // printf("count: %d\n", count);
  if (fd) {
    fclose(fd);
  }
  return count;
}

class Custom {
 public:
  Custom() {

    char* trajFile = "../example/high_level/rob01Inf.csv";
    fileTotalWayPoint = getFileLine(trajFile);

    _t.resize(fileTotalWayPoint); 
    _x.resize(fileTotalWayPoint); 
    _y.resize(fileTotalWayPoint); 
    _yaw.resize(fileTotalWayPoint);
    _vx.resize(fileTotalWayPoint);
    _vy.resize(fileTotalWayPoint); 
    _vyaw.resize(fileTotalWayPoint);

    // printf("###### %d\n", fileTotalWayPoint);
    FILE* _fd = fopen(trajFile, "r");
    int i = 0;
    robState stateTemp;
    while (i < fileTotalWayPoint) {
      // fscanf(_fd, "%f,%f,%f,%f,%f,%f,%f", &_t[i], &_x[i], &_y[i], &_yaw[i], &_vx[i], &_vy[i], &_vyaw[i]);
      fscanf(_fd, "%f,%f,%f,%f,%f,%f,%f", &stateTemp.time, &stateTemp.x, &stateTemp.y, &stateTemp.yaw, &stateTemp.vx, &stateTemp.vy, &stateTemp.w);
      _t[i] = stateTemp.time;
      _x[i] = stateTemp.x;
      _y[i] = stateTemp.y;
      _yaw[i] = stateTemp.yaw;
      _vx[i] = stateTemp.vx;
      _vy[i] = stateTemp.vy;
      _vyaw[i] = stateTemp.w;

      // printf("%d %f     ", i, _t[i]);
      // printf("%d %f,%f,%f,%f   ", i, _t[i],_x[i],_y[i],_yaw[i]);
      i++;
    }
    // printf("\n");
    fclose(_fd);

  }

  void control();

  unitree::robot::TestClient tc;

  float dt = 0.002;
  float count = 0;
  uint16_t iteration = 0;

  float tTotal = 0;
  float currT = 0;
  uint16_t fileTotalWayPoint = 0;
  uint16_t currLine = 0;
  std::vector<double> _t, _x, _y, _yaw, _vx, _vy, _vyaw;
};


void Custom::control() {

  tTotal += dt;
  for(int i=0; i < fileTotalWayPoint - 1; i++){
    if(tTotal >= _t[i] && tTotal < _t[i+1] && currLine < fileTotalWayPoint - 1 -30){
      currT = _t[i];
      currLine = i;
      // printf("%f   %d\n", currT, currLine);
    }
  }

  std::vector<PathPoint> path;
  for (int i=0; i<30; i++) {
    uint16_t nextLine = currLine + i;
    if(nextLine >= fileTotalWayPoint - 1) nextLine = fileTotalWayPoint - 1;

    PathPoint p;
    p.t_from_start = _t[nextLine] - _t[currLine];   // Must start at zero
    p.x = _x[nextLine];
    p.y = _y[nextLine];
    p.yaw = _yaw[nextLine];
    p.vx = _vx[nextLine];
    p.vy = _vy[nextLine];
    p.vyaw = _vyaw[nextLine];
    path.push_back(p);
  }
  
  int32_t ret;
  ret = tc.TrajectoryFollow(path);
  if(ret != 0){
    std::cout << "Call Path : " << ret << std::endl;
  }

  // gettimeofday(&tend_m, NULL);
  // std::cout<<"loop: "<< ((tend_m.tv_sec-tbegin_m.tv_sec)*1000000+(tend_m.tv_usec-tbegin_m.tv_usec))/1000.0 <<std::endl;
  // tbegin_m = tend_m;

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
