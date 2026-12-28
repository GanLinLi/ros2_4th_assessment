# ROS 2 第四次考核作业文档

## 1. GitHub 仓库链接
https://github.com/GanLinLi/ros2_4th_assessment

## 2. 任务 1：发布方 / 订阅方 API 笔记

| 类 / 方法 | 作用 | 参数 | 返回 | 调用时机 |
| --- | --- | --- | --- | --- |
| rclcpp::Node | 节点基类 | 节点名 | 节点对象 | main 创建节点时 |
| create_publisher<T>(topic, qos) | 创建发布者 | 话题名、队列深度 10 | Publisher<T>::SharedPtr | 节点初始化时 |
| publish(msg) | 发布消息 | 消息对象 | void | 每次发数据时 |
| create_wall_timer(period, cb) | 周期定时器 | 1s、回调 | TimerBase::SharedPtr | 节点初始化时 |
| create_subscription<T>(topic, qos, cb) | 创建订阅者 | 话题名、队列深度 10、回调 | Subscription<T>::SharedPtr | 节点初始化时 |
| msg_callback(msg) | 处理消息 | NumPair::SharedPtr | void | 收到消息时 |
| rclcpp::spin(node) | 事件循环 | 节点指针 | void | main 中 |
| rclcpp::shutdown() | 关闭 ROS 2 | 无 | void | main 结尾 |
| RCLCPP_INFO | 打印日志 | 日志器、格式串、参数 | void | 需要输出时 |

要点：话题匹配三要素（话题名、消息类型、QoS）；队列深度 10 = KEEP_LAST(10)；自定义消息由 rosidl_generate_interfaces 生成 task1_num_msg/msg/num_pair.hpp。

## 3. 任务 2：Action 类 / 方法 / 回调笔记与思考题

### 服务端
- rclcpp_action::create_server<CountUp>(node, "count_up", goal_cb, cancel_cb, accept_cb)
- handle_goal：校验 target，<=0 返回 REJECT，否则 ACCEPT_AND_EXECUTE
- handle_cancel：返回 ACCEPT
- handle_accepted：启动执行线程
- execute：每秒计数、publish_feedback、is_canceling() 检查取消、succeed(result) / canceled(result)

### 客户端
- rclcpp_action::create_client<CountUp>(node, "count_up")
- wait_for_action_server(10s)
- async_send_goal(goal, options)
- goal_response_callback：空句柄表示拒绝
- feedback_callback：第 3 次反馈时 async_cancel_goal
- result_callback：根据 result.code 打印 SUCCEEDED / CANCELED / ABORTED

### 思考题
1. Goal / Feedback / Result 区别：Goal 是起点，一次性，可被拒绝；Feedback 是过程进度，多次；Result 是终点，一次，带终态码。
2. 为什么用 Action 而不是 Topic：计数器有开始、过程、结束、可取消，需要目标校验、反馈、取消和终态；Topic 是单向数据流。Action 内部 = 服务 + 话题 + 状态机。

## 4. 任务 3：底层通信原理与问答题

### 通信栈分层
应用层 → 客户端库层（rclcpp/rclpy）→ RMW 抽象层（rmw_fastrtps_cpp / rmw_cyclonedds_cpp）→ DDS 实现层（Fast DDS / Cyclone DDS）。

### Topic 通信五步
发现（SPDP/SEDP，无 rosmaster）→ 匹配（话题名+类型+QoS）→ 序列化（CDR）→ 传输（UDP 默认，可 TCP/共享内存）→ 回调（执行器分发）。

### Action 底层
Action = 服务（send_goal / cancel_goal / get_result）+ 话题（feedback / status）+ 状态机（ACCEPTED → EXECUTING → CANCELING → CANCELED / SUCCEEDED / ABORTED）。

### Fast DDS 与 Cyclone DDS
Fast DDS：eProsima，Jazzy 默认，功能全；Cyclone DDS：Eclipse，轻量低延迟，export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp 切换。

### 问答题：ROS 2 真的是必须的吗？主要优势是什么？
不是必须的。也可用 DDS/Socket/ZeroMQ/MQTT。ROS 2 优势：通信模型标准化（Topic/Service/Action + .msg/.srv/.action 自动生成多语言代码）、节点解耦、DDS 去中心化发现与 QoS、工具链完整（rviz2/rqt/rosbag2/tf2/Nav2/MoveIt）、跨语言跨平台、生态大。
