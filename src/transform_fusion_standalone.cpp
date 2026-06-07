// ファイル名: src/transform_fusion_standalone.cpp

#include "imuPreintegration.cpp" // IMUPreintegrationと同じファイルを参照

// TransformFusionノードだけを起動するmain関数
int main(int argc, char** argv)
{   
    rclcpp::init(argc, argv);

    rclcpp::NodeOptions options;
    options.use_intra_process_comms(true);
    rclcpp::executors::SingleThreadedExecutor e;

    auto TF = std::make_shared<TransformFusion>(options);
    e.add_node(TF);

    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "\033[1;32m----> (Standalone) Transform Fusion Started.\033[0m");

    e.spin();

    rclcpp::shutdown();
    return 0;
}