# ROS 2 视觉组第四次考核

## 环境
- Ubuntu 24.04
- ROS 2 Jazzy Jalisco（桌面版，默认 Fast DDS）

## 编译
    mkdir -p ~/ros2_ws/src
    cp -r task1_num_msg task2_count_action ~/ros2_ws/src/
    cd ~/ros2_ws
    colcon build
    source install/setup.bash

若系统装有 Conda 导致报 No module named 'em'，先执行 conda deactivate，或使用：
    colcon build --cmake-args -DPython3_EXECUTABLE=/usr/bin/python3

## 任务 1：自定义消息 + 发布订阅
- 终端 A：ros2 run task1_num_msg num_publisher
- 终端 B：ros2 run task1_num_msg num_subscriber
- 预期：发布方每秒发布 num1、num2，订阅方打印两数之和。
- 截图：screenshots/task1_topic.png

## 任务 2：Action 计数器
- 终端 1：ros2 run task2_count_action count_up_server
- 终端 2 三个验收用例：
  - ros2 run task2_count_action count_up_client 5（SUCCEEDED，final_count = 5）
  - ros2 run task2_count_action count_up_client 0（目标被拒绝）
  - ros2 run task2_count_action count_up_client 10 3（CANCELED）
- 截图：
  - screenshots/task2_target5_succeeded.png
  - screenshots/task2_target0_rejected.png
  - screenshots/task2_target10_canceled.png

## 文档
API 笔记、回调笔记、思考题和底层通信原理笔记见 REPORT.md。
