#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "task1_num_msg/msg/num_pair.hpp"

using namespace std::chrono_literals;

class NumPublisher : public rclcpp::Node
{
public:
  NumPublisher()
  : Node("num_publisher"), count_(0)
  {
    // 1. 创建发布者：话题名 num_topic，队列深度 10
    publisher_ = this->create_publisher<task1_num_msg::msg::NumPair>("num_topic", 10);

    // 2. 创建 1 秒周期的定时器，到点就调用 publish_callback
    timer_ = this->create_wall_timer(
      1s,
      std::bind(&NumPublisher::publish_callback, this));
  }

private:
  void publish_callback()
  {
    auto msg = task1_num_msg::msg::NumPair();
    msg.num1 = count_;
    msg.num2 = count_ + 2;

    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "发布消息: num1=%d, num2=%d", msg.num1, msg.num2);

    count_++;
  }

  rclcpp::Publisher<task1_num_msg::msg::NumPair>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  int32_t count_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NumPublisher>());
  rclcpp::shutdown();
  return 0;
}
