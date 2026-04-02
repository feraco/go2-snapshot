#!/bin/bash

cd /unitree/module/graph_pid_ws

source install/setup.bash

{
ros2 launch hesai_lidar hesai_lidar_launch.py
}&
