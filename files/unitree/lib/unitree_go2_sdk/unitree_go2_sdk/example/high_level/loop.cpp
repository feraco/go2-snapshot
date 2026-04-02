/**********************************************************************
 Copyright (c) 2020-2023, Unitree Robotics.Co.Ltd. All rights reserved.
***********************************************************************/

#include "loop.h"
#include <sys/timerfd.h>
#include <unistd.h>
#include <cmath>
#include <iostream>

namespace UNITREE_LEGGED_SDK {

Loop::~Loop() { shutdown(); }

void Loop::start() {
  if (_isrunning) {
    std::cout << "[Error] Loop " << _name.c_str() << " is already running." << std::endl;
    return;
  }

  std::cout << "[Loop Start] named: " << _name.c_str() << " period: " << (int)(_period * 1000.0) << "(ms)" << std::endl;
  if (_bindCPU > 0) {
    _bind_cpu_flag = true;
    std::cout << "run at cpu: " << _bindCPU << std::endl;
  } else {
    _bind_cpu_flag = false;
    std::cout << "cpu unspecified" << std::endl;
  }

  _isrunning = true;
  _thread = std::thread(&Loop::entryFunc, this);
  if (_bind_cpu_flag == true) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(_bindCPU, &cpuset);
    if (0 != pthread_setaffinity_np(_thread.native_handle(), sizeof(cpu_set_t), &cpuset)) {
      std::cout << "Error: Set affinity failed." << std::endl;
      // exit(-2);
    }
  }
}

void Loop::shutdown() {
  if (!_isrunning) {
    std::cout << "[Warning] Loop " << _name.c_str() << " shutdown nothing." << std::endl;
    return;
  }
  _isrunning = false;
  // std::cout<<"[Loop] Waiting for "<<_name.c_str()<<" to shutdown..." <<std::endl;
  _thread.join();
  return;
  // std::cout<<"[Loop] Done!"<<std::endl;
}

void Loop::entryFunc() {
  auto timerFd = timerfd_create(CLOCK_MONOTONIC, 0);
  int seconds = (int)_period;
  int nanoseconds = (int)(1e9 * std::fmod(_period, 1.f));

  itimerspec timerSpec;
  timerSpec.it_interval.tv_sec = seconds;
  timerSpec.it_value.tv_sec = seconds;
  timerSpec.it_value.tv_nsec = nanoseconds;
  timerSpec.it_interval.tv_nsec = nanoseconds;

  timerfd_settime(timerFd, 0, &timerSpec, nullptr);
  unsigned long long missed = 0;

  while (_isrunning) {
    functionCB();
    int m = read(timerFd, &missed, sizeof(missed));
    (void)m;
  }

  std::cout << "[Loop End] named: " << _name.c_str() << std::endl;
}

}  // namespace UNITREE_LEGGED_SDK
