cmake_minimum_required(VERSION 3.5)
project(lio_sam_ros2)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -pthread -O3)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(std_srvs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(tf2_sensor_msgs REQUIRED)
find_package(tf2_eigen REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(OpenCV REQUIRED)
find_package(PCL REQUIRED)
find_package(GTSAM REQUIRED)
find_package(Eigen REQUIRED)
find_package(OpenMP REQUIRED)
find_package(Boost REQUIRED COMPONENTS timer)
find_package(livox_ros_driver2 REQUIRED)

find_package(CURL REQUIRED)
find_package(RapidJSON)

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()

include_directories(${CURL_INCLUDE_DIRS})

include_directories(
  include/lio_sam_ros2
)

include_directories(
  /unitree/module/graph_pid_ws/install/livox_ros_driver2/include
)

rosidl_generate_interfaces(${PROJECT_NAME} "msg/CloudInfo.msg" "msg/ScoreInfo.msg" "srv/SaveMap.srv" DEPENDENCIES std_msgs sensor_msgs std_srvs)

add_executable(encrypted src/encrypted.cpp)
target_link_libraries(encrypted ${CURL_LIBRARIES})
target_link_libraries(encrypted cryptopp)

add_executable(dencrypted src/dencrypted.cpp)
target_link_libraries(dencrypted cryptopp)

add_executable(${PROJECT_NAME}_lidar_checkout src/lidar_checkout.cpp)
ament_target_dependencies(${PROJECT_NAME}_lidar_checkout rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_lidar_checkout ${CURL_LIBRARIES})
target_link_libraries(${PROJECT_NAME}_lidar_checkout cryptopp)
rosidl_target_interfaces(${PROJECT_NAME}_lidar_checkout ${PROJECT_NAME} "rosidl_typesupport_cpp")


add_executable(${PROJECT_NAME}_featureExtraction src/featureExtraction.cpp)
ament_target_dependencies(${PROJECT_NAME}_featureExtraction rclcpp rclpy  std_msgs sensor_msgs geometry_msgs nav_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL)
rosidl_target_interfaces(${PROJECT_NAME}_featureExtraction ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_imageProjection src/imageProjection.cpp)
ament_target_dependencies(${PROJECT_NAME}_imageProjection rclcpp rclpy std_msgs sensor_msgs geometry_msgs nav_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL OpenMP livox_ros_driver2)
rosidl_target_interfaces(${PROJECT_NAME}_imageProjection ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_imuPreintegration src/imuPreintegration.cpp)
rosidl_target_interfaces(${PROJECT_NAME}_imuPreintegration ${PROJECT_NAME} "rosidl_typesupport_cpp")
ament_target_dependencies(${PROJECT_NAME}_imuPreintegration rclcpp rclpy std_msgs sensor_msgs geometry_msgs nav_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM Eigen)
target_link_libraries(${PROJECT_NAME}_imuPreintegration gtsam)

add_executable(${PROJECT_NAME}_dogOdomForMapping src/dogOdomForMapping.cpp)
ament_target_dependencies(${PROJECT_NAME}_dogOdomForMapping rclcpp rclpy std_msgs sensor_msgs geometry_msgs nav_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL)
rosidl_target_interfaces(${PROJECT_NAME}_dogOdomForMapping ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_dogOdomForReloc src/dogOdomForReloc.cpp)
ament_target_dependencies(${PROJECT_NAME}_dogOdomForReloc rclcpp rclpy std_msgs sensor_msgs geometry_msgs nav_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL)
rosidl_target_interfaces(${PROJECT_NAME}_dogOdomForReloc ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_mapOptmization src/mapOptmization.cpp src/Scancontext.cpp)
ament_target_dependencies(${PROJECT_NAME}_mapOptmization rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_mapOptmization gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_mapOptmization ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_globalLocalize src/globalLocalize.cpp)
ament_target_dependencies(${PROJECT_NAME}_globalLocalize rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_globalLocalize gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_globalLocalize ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_listenTF src/listenTF.cpp)
ament_target_dependencies(${PROJECT_NAME}_listenTF rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_listenTF gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_listenTF ${PROJECT_NAME} "rosidl_typesupport_cpp")

add_executable(${PROJECT_NAME}_logRecord src/logRecord.cpp)
ament_target_dependencies(${PROJECT_NAME}_logRecord rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_logRecord gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_logRecord ${PROJECT_NAME} "rosidl_typesupport_cpp")

# scinitial
add_executable(${PROJECT_NAME}_scinitial src/scinitial.cpp src/Scancontext.cpp)
ament_target_dependencies(${PROJECT_NAME}_scinitial rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM OpenMP)
target_link_libraries(${PROJECT_NAME}_scinitial gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_scinitial ${PROJECT_NAME} "rosidl_typesupport_cpp")

# IniPoseFromText
add_executable(${PROJECT_NAME}_IniPoseFromText src/IniPoseFromText.cpp)
ament_target_dependencies(${PROJECT_NAME}_IniPoseFromText rclcpp rclpy std_srvs std_msgs sensor_msgs geometry_msgs nav_msgs visualization_msgs tf2 tf2_ros tf2_eigen tf2_sensor_msgs tf2_geometry_msgs OpenCV PCL GTSAM )
target_link_libraries(${PROJECT_NAME}_IniPoseFromText gtsam)
rosidl_target_interfaces(${PROJECT_NAME}_IniPoseFromText ${PROJECT_NAME} "rosidl_typesupport_cpp")



install(
  DIRECTORY launch config srv
  DESTINATION share/${PROJECT_NAME}/
)

install(
  TARGETS dencrypted
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS encrypted
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_lidar_checkout
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_featureExtraction
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_imageProjection
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_imuPreintegration
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_dogOdomForMapping
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_dogOdomForReloc
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_mapOptmization
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_globalLocalize
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_listenTF
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_logRecord
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_scinitial
  DESTINATION lib/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}_IniPoseFromText
  DESTINATION lib/${PROJECT_NAME}
)


install(
  DIRECTORY "include/"
  DESTINATION include
)

ament_export_include_directories(include)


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

