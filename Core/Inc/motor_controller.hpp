#ifndef _MOTOR_CONTROLLER_HPP_
#define _MOTOR_CONTROLLER_HPP_

#ifdef __cplusplus

#include "GM6020.hpp"
#include "pid.hpp"

extern GM6020 motor0;
extern Pid speed_pid;
extern Pid position_pid;

enum class ControlMode {
    Speed,
    Position
};


class MotorController {
    public:
    MotorController(GM6020 &motor, Pid &speed_pid, Pid &position_pid, ControlMode mode);

    void setControlMode(ControlMode mode);
    ControlMode getControlMode(void);

    void setSpeed(float ref_speed);
    void setAngle(float ref_angle);
    float getAngle(void);

    private:
    GM6020 &motor_;
    Pid &speed_pid_;
    Pid &position_pid_;
    ControlMode mode_;
};

#endif

#ifdef __cplusplus
extern "C" {
#endif
void setSpeedWrapper(float ref_speed);
void setAngleWrapper(float ref_angle);

float getAngleWrapper(void);
#ifdef __cplusplus
}
#endif
#endif