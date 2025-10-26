<!--
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-26 10:45:07
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-26 10:53:17
 * @FilePath: \HW2\README.md
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
-->
# Homework 2

## 项目简介
本项目基于大疆 Robomaster C 板，通过 CAN 总线与 GM6020 电机进行通信，实现高性能的单环 PID 速度/角度控制。项目支持三种控制模式，可通过条件编译灵活切换，适合电机控制算法学习与二次开发。

## 项目原理
- 通过 CAN 总线以 1kHz 频率与 GM6020 电机进行数据收发。
- 使用自定义的 GM6020 类进行电机数据解析与控制信号封装。
- 采用 PID 类实现速度/角度的闭环控制。
- 通过定时器中断（TIM6）周期性执行控制逻辑。

## 使用方法
项目支持三种控制模式，通过 main.c 文件顶部的条件编译宏切换：

- `#define TESTCONTROL`：恒定速度测试模式，直接给定目标速度。
- `#define VELCONTROL`：正弦波速度跟踪模式，目标速度为正弦波变化。
- `#define ANGLECONTROL`：多目标角度切换模式，电机依次转到预设角度。

**切换方法**：
在 `main.c` 文件顶部，取消所需模式的注释，并注释掉其他模式。例如：
```c
//#define TESTCONTROL
//#define VELCONTROL
#define ANGLECONTROL
```
如需在速度控制和角度控制切换，还需要更改`motorController.cpp`中`MotorController`的`ControlMode`。

电机相关参数、速度/位置PID控制器参数位于`motorController.cpp`中。

## 主要文件与核心结构

### 1. GM6020.hpp / GM6020.cpp
- **GM6020 类**：
  - 封装了电机的 CAN 通信、数据解析、控制信号发送。
  - 主要成员：
    - `angle_`、`vel_`、`current_`、`temp_`：电机状态参数。
    - `setInput(float current)`：设置目标电流（-3A~3A）。
    - `decode(uint8_t* data)`：解析电机回传数据。

### 2. pid.hpp / pid.cpp
- **Pid 类**：
  - 实现标准 PID 控制算法。
  - 主要成员：
    - `PidParams`：PID 参数结构体（Kp, Ki, Kd）。
    - `PidData`：PID 运行时数据（ref, fdb, err, pout, iout, dout, output）。
    - `float pidCalc(const float ref, const float fdb)`：计算 PID 输出。

### 3. motor_controller.hpp / motor_controller.cpp
- **MotorController 类**：
  - 管理电机对象与 PID 控制器，支持速度/角度双环控制。
  - 电机对象和 PID 控制器的声明，控制模式的切换；
  - 主要成员：
    - `setSpeed(float ref_speed)`：速度环控制。
    - `setAngle(float ref_angle)`：角度环控制。
    - `getAngle()`：获取当前角度。

### 4. main.c
- 工程入口，初始化外设、CAN、定时器。
- 设置各目标参数（如设定速度曲线，设定角度等）。
- 在定时器中断回调中根据模式执行对应的控制逻辑。
- 通过 `setSpeedWrapper`、`setAngleWrapper` 等接口调用 C++ 控制核心。
