#!/bin/bash

cd /unitree/module/graph_pid_ws

source install/setup.bash

{
ros2 launch livox_ros_driver2 msg_MID360_launch.py
}&
