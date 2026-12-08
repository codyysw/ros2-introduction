#include <memory>
#include <optional>

#include "rclcpp/rclcpp.hpp"
#include "monitor_interfaces/msg/cpu_sample.hpp"
#include "monitor_interfaces/msg/cpu_stats.hpp"

namespace my_msg = monitor_interfaces::msg;

class PackageHandler
{
public:
    PackageHandler(size_t max_buff) : max_buffer(max_buff) { }

    std::optional<my_msg::CpuStats> flush(const rclcpp::Time& time) {
        if (!isReadyToFlush()) {
            return std::nullopt;
        }
        float avg = m_bufferSum / m_bufferSize;
        auto msg = my_msg::CpuStats();
        msg.header.frame_id = "filter";
        msg.header.stamp = time;
        msg.avg_usage_percent = avg;
        msg.max_usage_percent = m_maxSample;
        msg.sample_count = m_bufferSize;

        m_bufferSum = 0;
        m_bufferSize = 0;
        m_maxSample = 0;
        m_minSample = 100;
        return msg;
    }
    void feedBuffer(float sample)
    {
        m_bufferSum += sample;
        m_bufferSize++;
        m_maxSample = std::max(sample, m_maxSample);
        m_minSample = std::min(sample, m_minSample);
    }
private:
    const size_t max_buffer = 10;
    bool isReadyToFlush() const { return m_bufferSize >= max_buffer; }
    float m_bufferSum = 0;
    size_t m_bufferSize = 0;
    float m_maxSample = 0;
    float m_minSample = 100;
};

void logCpuStats(const rclcpp::Logger& logger, const my_msg::CpuStats& msg)
{
    RCLCPP_INFO(
        logger,
        "[%d.%09u | %s] CPU AVG: %.2f%% | MAX: %.2f%% (samples: %u)",
        msg.header.stamp.sec,
        msg.header.stamp.nanosec,
        msg.header.frame_id.c_str(),
        msg.avg_usage_percent,
        msg.max_usage_percent,
        msg.sample_count
    );
}

class DataFilter : public rclcpp::Node
{
public:
    explicit DataFilter() : Node("data_filter"), m_handler(this->declare_parameter<int8_t>("max_buffer", 10))
    {
        m_publisher = this->create_publisher<my_msg::CpuStats>("agg_data", 10);

        auto raw_data_topic_callback = [this](const monitor_interfaces::msg::CpuSample& msg) {
            m_handler.feedBuffer(msg.usage_percent);
            auto flush = m_handler.flush(this->now());
            if (flush) {
                logCpuStats(this->get_logger(), *flush);
                auto out_msg = my_msg::CpuStats();
                out_msg = *flush;
                this->m_publisher->publish(out_msg);
            }
        };
        m_subscription = this->create_subscription<monitor_interfaces::msg::CpuSample>("raw_data", rclcpp::SensorDataQoS(), raw_data_topic_callback);
    }
private:
    PackageHandler m_handler;
    rclcpp::Publisher<my_msg::CpuStats>::SharedPtr m_publisher;
    rclcpp::Subscription<monitor_interfaces::msg::CpuSample>::SharedPtr m_subscription;

};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DataFilter>());

    rclcpp::shutdown();
    return 0;
}