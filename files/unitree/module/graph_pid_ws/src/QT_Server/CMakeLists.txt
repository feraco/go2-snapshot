cmake_minimum_required(VERSION 3.5)
project(QT_Server)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

# set(OpenCV_INCLUDE_DIRS "/usr/include/opencv4")

# add after
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED) 
find_package(PCL REQUIRED)

find_package(sensor_msgs REQUIRED)

find_package(OpenCV 4 REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)

# 找到自定义消息功能包
find_package(unitree_interfaces REQUIRED)
find_package(graph_msg REQUIRED)


include_directories(
  include/graph_process
  )
link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})

#lz
add_executable(UnitreeSlam src/test1.cpp)
ament_target_dependencies(
  UnitreeSlam 
  rclcpp 
  std_msgs
  nav_msgs
  PCL
  sensor_msgs
  geometry_msgs
  unitree_interfaces
  graph_msg
  cv_bridge
  image_transport
)
target_link_libraries(UnitreeSlam ${PCL_LIBRARIES}
${OpenCV_LIBS})
install(TARGETS
    UnitreeSlam
    DESTINATION lib/${PROJECT_NAME}
  )  
#lz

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
