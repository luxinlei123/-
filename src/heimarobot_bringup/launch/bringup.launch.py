import launch
import launch_ros
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackageShare
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource

def generate_launch_description():
    heimarobot_bringup_dir = get_package_share_directory(
        'heimarobot_bringup')
   

    urdf2tf = launch.actions.IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            [heimarobot_bringup_dir, '/launch', '/urdf2tf.launch.py']),
    )

    odom2tf = launch_ros.actions.Node(
        package='heimarobot_bringup',
        executable='odom2tf',
        output='screen'
    )

    microros_agent = launch_ros.actions.Node(
        package='micro_ros_agent',
        executable='micro_ros_agent',
        arguments=['udp4','--port','8888'],
        output='screen'
    )

    #=====================添加LD14激光雷达启动文件=================================
    ldlidar_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            FindPackageShare('ldlidar'),
            '/launch/ld14pnet.launch.py'
        ])
    )

    # 使用 TimerAction 启动后 5 秒执行 ydlidar 节点
    #ydlidar_delay = launch.actions.TimerAction(period=5.0, actions=[ydlidar])
    return launch.LaunchDescription([
        urdf2tf,
        odom2tf,
        microros_agent,
        ldlidar_launch,
    ])