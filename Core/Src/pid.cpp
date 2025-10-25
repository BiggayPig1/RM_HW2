#include "pid.hpp"

Pid::Pid(const PidParams &params)
    : params_(params), datas_{}, last_datas_{} {}

Pid::~Pid() = default;

void Pid::setParams(PidParams &params) {
    params_ = params;
}

PidParams Pid::getParams(void) {
    return params_;
}

void Pid::reset(void) {
    datas_ = {};
    last_datas_ = {};
}

float Pid::pidCalc(const float ref, const float fdb) {
    datas_.ref = ref;
    datas_.fdb = fdb;
    datas_.err = datas_.ref - datas_.fdb;

    datas_.pout = params_.Kp * datas_.err;
    datas_.iout += params_.Ki * datas_.err;
    datas_.dout = params_.Kd * (datas_.err - last_datas_.err);

    datas_.output = datas_.pout + datas_.iout + datas_.dout;

    last_datas_ = datas_;

    return datas_.output;
}