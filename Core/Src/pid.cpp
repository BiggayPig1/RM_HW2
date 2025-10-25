/*
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-21 08:44:00
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-25 21:10:57
 * @FilePath: \HW2\Core\Src\pid.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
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
    last_datas_ = {};
}

float Pid::pidCalc(const float ref, const float fdb) {
    datas_.ref = ref;
    datas_.fdb = fdb;
    datas_.err = datas_.ref - datas_.fdb;

    datas_.pout = params_.Kp * datas_.err;

    datas_.iout += params_.Ki * (datas_.err + last_datas_.err) / 2.0f;


    datas_.dout = params_.Kd * (datas_.err - last_datas_.err);

    datas_.output = datas_.pout;
    datas_.output += datas_.iout;
    datas_.output += datas_.dout;

    last_datas_ = datas_;

    return datas_.output;
}