/*
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-21 09:36:21
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-26 10:20:21
 * @FilePath: \HW2\Core\Src\motor_controller.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "motor_controller.hpp"
#include "GM6020.hpp"
#include "pid.hpp"

GM6020 motor0(1, &hcan1);
Pid speed_pid({.Kp = 2e-4f, .Ki = 1e-6f, .Kd = 2e-4f});
Pid position_pid({.Kp = 20.0f, .Ki = 0.0f, .Kd = 1.0f});
MotorController myMotor(motor0, speed_pid, position_pid, ControlMode::Position);


MotorController::MotorController(GM6020 &motor, Pid &speed_pid, Pid &position_pid, ControlMode mode)
    : motor_(motor), speed_pid_(speed_pid), position_pid_(position_pid), mode_(mode) {}

void MotorController::setControlMode(ControlMode mode) {
    if(mode_ != mode) {
        mode_ = mode;
        speed_pid_.reset();
        position_pid_.reset();
    }
}

ControlMode MotorController::getControlMode(void) {
    return mode_;
}

void MotorController::setSpeed(float ref_speed) {
    if (mode_ == ControlMode::Speed) {
        float curr_vel = motor_.vel();
        float control_output = speed_pid_.pidCalc(ref_speed, curr_vel);
        motor_.setInput(control_output);
    }
}

void MotorController::setAngle(float ref_angle) {
    if (mode_ == ControlMode::Position) {
        float cur_angle = motor_.angle();
        float cur_vel = motor_.vel();

        float err = ref_angle - cur_angle;
        if (err > 180.0f) err -= 360.0f;
        if (err < -180.0f) err += 360.0f;

        float speed_ref = position_pid_.pidCalc(err, 0.0f);
        float control_output = speed_pid_.pidCalc(speed_ref, cur_vel);

        motor_.setInput(control_output);
    }
}

float MotorController::getAngle(void) {
    return motor_.getAngle();
}

void setSpeedWrapper(float ref_speed) {
    myMotor.setSpeed(ref_speed);
}

void setAngleWrapper(float ref_angle) {
    myMotor.setAngle(ref_angle);
}

float getAngleWrapper(void) {
    return myMotor.getAngle();
}