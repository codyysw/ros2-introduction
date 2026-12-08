from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    log_level = "info"
    data_collector = Node(
        package='system_monitor',
        executable='data_collector',
        name='data_collector',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
    )

    data_filter = Node(
        package='system_monitor',
        executable='data_filter',
        name='data_filter',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
    )

    watchdog = Node(
        package='system_monitor',
        executable='watchdog',
        name='watchdog',
        output='screen',
        emulate_tty=True,
        arguments=['--ros-args', '--log-level', log_level],
    )

    return LaunchDescription([
        data_collector,
        data_filter,
        watchdog,
    ])