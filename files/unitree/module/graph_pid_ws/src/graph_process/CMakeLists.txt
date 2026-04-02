cmake_minimum_required(VERSION 3.5)
project(graph_process)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(graph_msg REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(unitree_interfaces REQUIRED)

include_directories(
  include/graph_process
  )

add_executable(map_management src/map_management.cpp)
ament_target_dependencies(map_management rclcpp graph_msg std_msgs)

add_executable(pub_graph src/demo/pub_graph.cpp)
ament_target_dependencies(pub_graph rclcpp graph_msg std_msgs)

add_executable(pub_graph_from_csv src/demo/pub_graph_from_csv.cpp)
ament_target_dependencies(pub_graph_from_csv rclcpp graph_msg std_msgs)

add_executable(main_process src/main_process.cpp)
ament_target_dependencies(main_process rclcpp graph_msg std_msgs nav_msgs)

add_executable(pub_goal src/demo/pub_goal.cpp)
ament_target_dependencies(pub_goal rclcpp graph_msg std_msgs nav_msgs)

add_executable(pub_goal_charging src/demo/pub_goal_charging.cpp)
ament_target_dependencies(pub_goal_charging rclcpp graph_msg std_msgs nav_msgs unitree_interfaces)


add_executable(pub_goal_charging_new src/demo/pub_goal_charging_new.cpp)
ament_target_dependencies(pub_goal_charging_new rclcpp graph_msg std_msgs nav_msgs unitree_interfaces)

add_executable(path_management src/path_management.cpp)
ament_target_dependencies(path_management rclcpp graph_msg std_msgs nav_msgs)

add_executable(graph_visual src/graph_visual.cpp)
ament_target_dependencies(graph_visual rclcpp graph_msg std_msgs nav_msgs visualization_msgs)


add_executable(graph_make_map_new src/graph_make_map_new.cpp)
ament_target_dependencies(graph_make_map_new rclcpp graph_msg std_msgs nav_msgs visualization_msgs geometry_msgs)

add_executable(graph_make_map_noedge_new src/graph_make_map_noedge_new.cpp)
ament_target_dependencies(graph_make_map_noedge_new rclcpp graph_msg std_msgs nav_msgs visualization_msgs geometry_msgs)

# add_executable(graph_make_map_new src/graph_make_map_new.cpp)
# ament_target_dependencies(graph_make_map_new rclcpp graph_msg std_msgs nav_msgs visualization_msgs geometry_msgs)
install(
  DIRECTORY launch  
  DESTINATION share/${PROJECT_NAME}/
)

install(TARGETS
  pub_goal_charging_new
  pub_goal_charging
  graph_make_map_noedge_new
  graph_make_map_new
  graph_visual
  path_management
  pub_goal
  map_management
  pub_graph
  pub_graph_from_csv
  main_process
  DESTINATION lib/${PROJECT_NAME})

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

ament_package()
