from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from pathlib import Path
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    config_file = str(
        Path(get_package_share_directory('system_monitor')) 
        / 'config' 
        / 'params.yaml'
    )
    log_level = "info"
    data_collector = Node(
        package='system_monitor',
        executable='data_collector',
        name='data_collector',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
        parameters=[config_file]
    )

    data_filter = Node(
        package='system_monitor',
        executable='data_filter',
        name='data_filter',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
        parameters=[config_file]
    )

    watchdog = Node(
        package='system_monitor',
        executable='watchdog',
        name='watchdog',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
        parameters=[config_file]
    )

    return LaunchDescription([
        data_collector,
        data_filter,
        watchdog,
    ])