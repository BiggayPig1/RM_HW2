/*
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-21 08:43:43
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-25 11:02:23
 * @FilePath: \HW2\Core\Inc\pid.hpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef _PID_HPP_
#define _PID_HPP_

typedef struct _pidparams {
    float Kp;
    float Ki;
    float Kd;
} PidParams;

typedef struct _piddata {
    volatile float ref;
    volatile float fdb;
    volatile float err;
    volatile float pout;
    volatile float iout;
    volatile float dout;
    volatile float output;
} PidData;

class Pid {
    public:
    Pid(const PidParams &params);
    ~Pid();

    void setParams(PidParams &params);
    PidParams getParams(void);

    void reset(void);

    float pidCalc(const float ref, const float fdb);

    private:
    PidParams params_;

    PidData datas_;
    PidData last_datas_;
};
#endif