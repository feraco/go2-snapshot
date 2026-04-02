# 导入库
import os
import sys

import launch
import launch_ros.actions
from launch.substitutions import LaunchConfiguration
from launch.actions import IncludeLaunchDescription,TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource

from ament_index_python.packages import get_package_share_directory  # 查询功能包路径的方法

template_matching_path = os.path.join(os.path.abspath('.'), 'src', 'template_matching')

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

    config_dir = launch.substitutions.LaunchConfiguration(
        'config_dir',
        default=os.path.join(
            template_matching_path,
            # get_package_share_directory('template_matching'),
            'configs',
            'params.yaml'))    

    template_match = launch_ros.actions.Node(
        package="template_matching",
        executable="template_match",
        parameters=[{config_dir},{'savePCDDirectory': map_name_dir}],
        output='screen'
        )

    return launch.LaunchDescription([
            template_match,
            ])
