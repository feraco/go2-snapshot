#!/bin/bash

cd /unitree/module/graph_pid_ws
source install/setup.bash
{
ros2 launch pid_tracing pid_tracing.launch.py

}&

cd /unitree/module/graph_pid_ws
source install/setup.bash
{
ros2 launch graph_process graph_star.launch.py

}&


