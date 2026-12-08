#include <memory>
#include <string>
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>

#include "rclcpp/rclcpp.hpp"
#include "monitor_interfaces/msg/cpu_sample.hpp"

class CpuReader {
public:
  float get_usage() {
    std::ifstream file("/proc/stat");
    std::string line;
    if (!std::getline(file, line)) {
      return 0.0f;
    }

    std::istringstream ss(line);
    std::string cpu_label;
    unsigned long long user, nice, system, idle, iowait, irq, softirq, steal;
    ss >> cpu_label >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    unsigned long long idle_time = idle + iowait;
    unsigned long long non_idle_time = user + nice + system + irq + softirq + steal;
    unsigned long long total_time = idle_time + non_idle_time;

    // Przy pierwszym wywołaniu tylko zapisujemy punkt odniesienia
    if (!initialized_) {
      prev_total_ = total_time;
      prev_idle_ = idle_time;
      initialized_ = true;
      return 0.0f;
    }

    unsigned long long delta_total = total_time - prev_total_;
    unsigned long long delta_idle = idle_time - prev_idle_;

    prev_total_ = total_time;
    prev_idle_ = idle_time;

    if (delta_total == 0) {
      return 0.0f;
    }

    return 100.0f * (delta_total - delta_idle) / static_cast<float>(delta_total);
  }

private:
  bool initialized_ = false;
  unsigned long long prev_total_ = 0;
  unsigned long long prev_idle_ = 0;
};

void debugTopic(const rclcpp::Logger& logger, const monitor_interfaces::msg::CpuSample& msg)
{
    RCLCPP_DEBUG_STREAM(
        logger, 
        "[ STAMP: " << msg.header.stamp.sec << "." << msg.header.stamp.nanosec
        << " -- ID: " << msg.header.frame_id << " ]: "
        << msg.usage_percent
    );
}

class DataCollector : public rclcpp::Node
{
public:
    explicit DataCollector() 
    : Node("data_collector"), 
    s_sample_interval_ms(this->declare_parameter<int16_t>("sample_interval_ms", 50))
    {
        m_publisher = this->create_publisher<monitor_interfaces::msg::CpuSample>("raw_data", rclcpp::SensorDataQoS());
        auto timer_callback = [this]() -> void {
            auto msg = monitor_interfaces::msg::CpuSample();
            msg.header.stamp = this->now();
            msg.header.frame_id = "collector";
            msg.usage_percent = m_reader.get_usage();
            debugTopic(this->get_logger(), msg);
            this->m_publisher->publish(msg);
        };
        m_timer = this->create_wall_timer(std::chrono::milliseconds(s_sample_interval_ms), timer_callback);
    }

private:
    CpuReader m_reader;
    rclcpp::Publisher<monitor_interfaces::msg::CpuSample>::SharedPtr m_publisher;
    rclcpp::TimerBase::SharedPtr m_timer;
    const size_t s_sample_interval_ms;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DataCollector>());
  rclcpp::shutdown();
  return 0;
}