# 导入库
import os

import launch
import launch_ros.actions
from launch.actions import IncludeLaunchDescription,TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource

# from ament_index_python.packages import get_package_share_directory  # 查询功能包路径的方法

pid_tracing_path = os.path.join(os.path.abspath('.'), 'src', 'pid_tracing')

# 定义函数名称为：generate_launch_description
def generate_launch_description():
    config_dir = launch.substitutions.LaunchConfiguration(
        'config_dir',
        default=os.path.join(
            pid_tracing_path,  
            # get_package_share_directory('pid_tracing'),    # 获取 功能包 名称
            'configs',
            'params.yaml'))    

    # 创建Actions.Node对象，标明node所在位置
    pid_tracing = launch_ros.actions.Node(
        package="pid_tracing",     # 功能包
        executable="pid_tracing",  # 节点名
        parameters=[config_dir],   # 读取参数
        output='screen'
        )

    return launch.LaunchDescription([
        launch.actions.DeclareLaunchArgument(
            'config_dir',
            default_value=config_dir,
            description='Full path to mapping parameter file to load'),
            pid_tracing,
            ])