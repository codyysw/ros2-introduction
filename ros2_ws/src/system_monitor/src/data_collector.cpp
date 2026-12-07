#include <memory>
#include <string>
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"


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


class DataCollector : public rclcpp::Node
{
public:
    explicit DataCollector() : Node("data_collector")
    {
        m_publisher = this->create_publisher<std_msgs::msg::Float32>("raw_data", rclcpp::SensorDataQoS());
        auto timer_callback = [this]() -> void {
            auto msg = std_msgs::msg::Float32();
            msg.data = m_reader.get_usage();
            RCLCPP_DEBUG(this->get_logger(),"[CPU %%USAGE]: %.2f", msg.data);
            this->m_publisher->publish(msg);
        };
        m_timer = this->create_wall_timer(std::chrono::milliseconds(DELAY), timer_callback);
    }

private:
    CpuReader m_reader;
    rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr m_publisher;
    rclcpp::TimerBase::SharedPtr m_timer;
    constexpr static size_t DELAY = 50;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DataCollector>());
  rclcpp::shutdown();
  return 0;
}