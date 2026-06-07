// ファイル名: src/imu_preintegration_standalone.cpp

#include "imuPreintegration.cpp" // 既存のコードをそのまま流用します

// IMUPreintegrationノードだけを起動するmain関数
int main(int argc, char** argv)
{   
    rclcpp::init(argc, argv);

    rclcpp::NodeOptions options;
    options.use_intra_process_comms(true);
    rclcpp::executors::SingleThreadedExecutor e;

    auto ImuP = std::make_shared<IMUPreintegration>(options);
    e.add_node(ImuP);

    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "\033[1;32m----> (TEST) Standalone IMU Preintegration Started.\033[0m");

    e.spin();

    rclcpp::shutdown();
    return 0;
}