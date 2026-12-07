#include <memory>
#include <optional>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

class PackageHandler
{
public:
    std::optional<float> flush() {
        if (!isReadyToFlush()) {
            return std::nullopt;
        }
        float avg = m_bufferSum / m_bufferSize;
        m_bufferSum = 0;
        m_bufferSize = 0;
        return avg;
    }
    void feedBuffer(float sample)
    {
        m_bufferSum += sample;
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
    explicit DataFilter() : Node("data_filter")
    {
        m_publisher = this->create_publisher<std_msgs::msg::Float32>("agg_data", 10);

        auto raw_data_topic_callback = [this](const std_msgs::msg::Float32& msg) {
            m_handler.feedBuffer(msg.data);
            auto flush = m_handler.flush();
            if (flush) {
                RCLCPP_INFO(this->get_logger(), "[CPU AVG USAGE]: %0.2f", *flush);
                auto out_msg = std_msgs::msg::Float32();
                out_msg.data = *flush;
                this->m_publisher->publish(out_msg);
            }
        };
        m_subscription = this->create_subscription<std_msgs::msg::Float32>("raw_data", rclcpp::SensorDataQoS(), raw_data_topic_callback);
    }
private:
    PackageHandler m_handler;
    rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr m_publisher;
    rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr m_subscription;

};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DataFilter>());

    rclcpp::shutdown();
    return 0;
}