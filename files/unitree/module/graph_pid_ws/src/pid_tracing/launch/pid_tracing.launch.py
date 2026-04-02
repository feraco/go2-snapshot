# 导入库
import os
import sys

import launch
import launch_ros.actions
from launch.actions import IncludeLaunchDescription,TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource

# from ament_index_python.packages import get_package_share_directory  # 查询功能包路径的方法

pid_tracing_path = os.path.join(os.path.abspath('.'), 'src', 'pid_tracing')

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

# 获取充电房的 pcd 名字
template_matching_map_name = my_get_path()

# 定义函数名称为：generate_launch_description
def generate_launch_description():

    # 读取yaml参数
    pid_tracing_config_dir = launch.substitutions.LaunchConfiguration(
        'pid_tracing_config_dir',
        default=os.path.join(
            pid_tracing_path,  
            # get_package_share_directory('pid_tracing'),    # 获取 功能包 名称
            'configs',
            'params.yaml'))   

    # 读取yaml参数
    template_match_config_dir = launch.substitutions.LaunchConfiguration(
        'template_match_config_dir',
        default=os.path.join(
            template_matching_path,  
            # get_package_share_directory('pid_tracing'),    # 获取 功能包 名称
            'configs',
            'params.yaml'))   

    # 创建Actions.Node对象，标明node所在位置
    pid_tracing = launch_ros.actions.Node(
        package="pid_tracing",     # 功能包
        executable="go2_pid_tracing",  # 节点名
        parameters=[pid_tracing_config_dir],   # 读取参数
        output='screen'
        )

    # 创建Actions.Node对象，标明node所在位置
    tocharge = launch_ros.actions.Node(
        package="pid_tracing",     # 功能包
        executable="tocharge",  # 节点名
        parameters=[pid_tracing_config_dir],   # 读取参数
        output='screen'
        )

    # 创建Actions.Node对象，标明node所在位置
    template_match = launch_ros.actions.Node(
        package="template_matching",     # 功能包
        executable="template_match",  # 节点名
        parameters=[{template_match_config_dir},{'savePCDDirectory': template_matching_map_name}],   # 读取参数
        output='screen'
        )

    # 创建Actions.Node对象，标明node所在位置
    tocharge = launch_ros.actions.Node(
        package="pid_tracing",     # 功能包
        executable="tocharge",  # 节点名
        parameters=[pid_tracing_config_dir],   # 读取参数
        output='screen'
        )

    return launch.LaunchDescription([
            pid_tracing,
            #tocharge,
            #template_match,
            ])
