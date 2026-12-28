#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "task1_num_msg/msg/num_pair.hpp"

class NumSubscriber : public rclcpp::Node
{
public:
  NumSubscriber()
  : Node("num_subscriber")
  {
    // 话题名、消息类型必须和发布方完全一致
    subscription_ = this->create_subscription<task1_num_msg::msg::NumPair>(
      "num_topic", 10,
      std::bind(&NumSubscriber::msg_callback, this, std::placeholders::_1));
  }

private:
  void msg_callback(const task1_num_msg::msg::NumPair::SharedPtr msg)
  {
    int sum = msg->num1 + msg->num2;
    RCLCPP_INFO(
      this->get_logger(),
      "收到 num1=%d, num2=%d, 两数之和=%d",
      msg->num1, msg->num2, sum);
  }

  rclcpp::Subscription<task1_num_msg::msg::NumPair>::SharedPtr subscription_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NumSubscriber>());
  rclcpp::shutdown();
  return 0;
}
