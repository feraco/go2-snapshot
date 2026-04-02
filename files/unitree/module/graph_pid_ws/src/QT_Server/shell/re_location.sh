#!/bin/bash

cd /unitree/module/graph_pid_ws

source install/setup.bash
{
ros2 run send_cmd high_rate_state
}&

{
ros2 run go2_control_by_sdk send_cmd
}&

source install/setup.bash
{
ros2 launch task navigation_without_nav2_qt_test.launch.py
}&


