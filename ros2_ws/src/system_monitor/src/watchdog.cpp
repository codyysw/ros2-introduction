#include <memory>
#include <optional>

#include "rclcpp/rclcpp.hpp"
//#include "std_msgs/msg/float32.hpp"
#include "monitor_interfaces/msg/cpu_stats.hpp"

namespace my_msg = monitor_interfaces::msg;

namespace colors {
    constexpr auto kGreen = "\\033[32m";
    constexpr auto kBlue = "\\033[34m";
    constexpr auto kYellow = "\\033[33m";
    constexpr auto kRed = "\\033[31m";
    constexpr auto kReset = "\\033[0m";
}

void handleUsage(const rclcpp::Logger& logger, float usage) 
{
    if (usage < 10) {
        RCLCPP_DEBUG(logger, "LOW: %0.2f", usage);
        return;
    }
    if (usage < 25) {
        RCLCPP_INFO(logger, "AVG: %0.2f", usage);
        return;
    }
    if (usage < 50) {
        RCLCPP_WARN(logger, "HIGH: %0.2f", usage);
        return;
    }
    RCLCPP_ERROR(logger, "EXTREME: %0.2f", usage);
    return;
}

class WatchDog : public rclcpp::Node
{
public:
    explicit WatchDog() : Node("watchdog")
    {
        auto agg_data_topic_callback = [this](const my_msg::CpuStats& msg)
        {
            handleUsage(this->get_logger(), msg.avg_usage_percent);
        };
        m_subscription = this->create_subscription<my_msg::CpuStats>("agg_data", 10, agg_data_topic_callback);
    }

private:
    rclcpp::Subscription<my_msg::CpuStats>::SharedPtr m_subscription;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WatchDog>());

    rclcpp::shutdown();
    return 0;
}