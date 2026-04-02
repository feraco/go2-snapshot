# 导入库
import os
import sys

import launch
import launch_ros.actions
from launch.substitutions import LaunchConfiguration
from launch.actions import IncludeLaunchDescription,TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource

from ament_index_python.packages import get_package_share_directory  # 查询功能包路径的方法


def my_get_path():
    # # 参数是 map_name:=test
    # my_map_name = sys.argv[4]
    # mapname = my_map_name[10:]
    # return os.path.join(os.path.abspath('.'),'src','task','maps','pcd',mapname)
    argc = len(sys.argv)

    if argc < 5:
        mapname = 'default'+ '/'

    else:
        # 参数是 map_name:=test
        my_map_name = sys.argv[4]
        mapname = my_map_name[10:] + '/'

    return os.path.join(os.path.abspath('.'),'src','task','maps','recharge_pcd',mapname)


# 定义函数名称为：generate_launch_description
def generate_launch_description():

    map_name_dir = LaunchConfiguration(
        'map_name_dir',
        default=os.path.join(
            my_get_path()
            )
    )

    dog_control = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(os.path.abspath('.'), 'src', 'dog_control', 'launch', 'dog_control_B1.launch.py'))
        )   

    rslidar = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(os.path.abspath('.'), 'src', 'HesaiLidar_General_ROS-ROS2', 'launch', 'hesai_lidar_launch.py'))
        )  

    config_dir = launch.substitutions.LaunchConfiguration(
        'config_dir',
        default=os.path.join(
            get_package_share_directory('template_matching'),
            'config',
            'params.yaml'))    

    template_match = launch_ros.actions.Node(
        package="template_matching",
        executable="template_match",
        parameters=[{config_dir},{'savePCDDirectory': map_name_dir}],
        output='screen'
        )

    return launch.LaunchDescription([
        launch.actions.DeclareLaunchArgument(
            'config_dir',
            default_value=config_dir,
            description='Full path to mapping parameter file to load'),
            # dog_control,
            # rslidar,
            template_match,
            # TimerAction(period=1.0,actions=
            # [
            #     template_match,
            # ]), # 延时启动
            ])
