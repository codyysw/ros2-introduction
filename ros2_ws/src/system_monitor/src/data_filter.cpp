#include <memory>
// #include <string>
// #include <chrono>
// #include <thread>
// #include <fstream>
// #include <sstream>
#include <vector>
#include <optional>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

class PackageHandler
{
public:
    PackageHandler() : m_bufferSum{0}, m_bufferSize{0}
    {

    }
    std::optional<float> flush() {
        if (!isReadyToFlush()) {
            return std::nullopt;
        }
        float avg = m_bufferSum / m_bufferSize;
        m_bufferSum = 0;
        m_bufferSize = 0;
        return avg;
    }
    void feedBuffer(const std_msgs::msg::Float32& msg)
    {
        m_bufferSum += msg.data;
        m_bufferSize++;
    }
private:
    constexpr static size_t MAX_BUFFER = 10;
    bool isReadyToFlush() const { return m_bufferSize >= MAX_BUFFER; }
    float m_bufferSum = 0;
    size_t m_bufferSize = 0;
};

class DataFilter : public rclcpp::Node
{
public:
    DataFilter() : Node("data_filter")
    {
        auto raw_data_topic_callback = [this](const std_msgs::msg::Float32& msg) {
            m_handler.feedBuffer(msg);
            auto flush = m_handler.flush();
            if (flush) {
                RCLCPP_INFO(this->get_logger(), "[CPU USAGE]: %0.2f", *flush);
            }
                
        };
        m_subscription = this->create_subscription<std_msgs::msg::Float32>("raw_data", 10, raw_data_topic_callback);
    }
private:
    PackageHandler m_handler;
    rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr m_subscription;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DataFilter>());

    rclcpp::shutdown();
    return 0;
}