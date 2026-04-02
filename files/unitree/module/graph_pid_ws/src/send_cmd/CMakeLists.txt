cmake_minimum_required(VERSION 3.5)
project(send_cmd)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_PREFIX_PATH /unitree/module/graph_pid_ws/install/unitree_go/share/unitree_go/cmake/)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(unitree_go REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # uncomment the line when a copyright and license is not present in all source files
  #set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # uncomment the line when this package is not in a git repo
  #set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(send_sport_cmd src/send_sport_cmd.cpp)
ament_target_dependencies(send_sport_cmd rclcpp std_msgs unitree_go)

add_executable(high_rate_state src/rec_state2imu_odom.cpp)
ament_target_dependencies(high_rate_state rclcpp std_msgs unitree_go nav_msgs sensor_msgs)

add_executable(low_rate_state src/state2imu_odom-low-high-rate.cpp)
ament_target_dependencies(low_rate_state rclcpp std_msgs unitree_go nav_msgs sensor_msgs)

add_executable(timer_state src/timer_state.cpp)
ament_target_dependencies(timer_state rclcpp std_msgs unitree_go nav_msgs sensor_msgs)

add_executable(auto_recharge src/auto_recharge.cpp)
ament_target_dependencies(auto_recharge rclcpp std_msgs unitree_go nav_msgs sensor_msgs)

install(TARGETS
  send_sport_cmd
  high_rate_state
  low_rate_state
  timer_state
  auto_recharge

  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
