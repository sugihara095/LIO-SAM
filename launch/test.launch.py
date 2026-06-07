# ファイル名: launch/test.launch.py

from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():

    share_dir = get_package_share_directory('lio_sam')
    parameter_file = os.path.join(share_dir, 'config', 'params.yaml')

    return LaunchDescription([
        Node(
            package='lio_sam',
            executable='imu_preintegration_standalone_node', # 新しく作った実行ファイルを指定
            name='lio_sam_imuPreintegration',                # ノード名は元と同じにする
            parameters=[parameter_file],
            output='screen'
        )
    ])