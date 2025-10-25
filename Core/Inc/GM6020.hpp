/*
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-20 16:22:59
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-21 09:33:42
 * @FilePath: \HW2\Core\Inc\GM6020.hpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifdef __cplusplus
#ifndef _GM6020_H_
#define _GM6020_H_
#include <stdint.h>
#include "HW_can.hpp"

class GM6020 {
    public:
    GM6020(uint32_t id, CAN_HandleTypeDef* can);
    ~GM6020();

    uint32_t txId(void);
    uint32_t rxId(void);

    float angle(void);
    float vel(void);
    float current(void);
    float temp(void);

    void setInput(float current);
    float getAngle(void);
    
    bool encode(uint8_t* data);
    bool decode(uint8_t* data);

    
    private:
    uint32_t id_;
    CAN_HandleTypeDef* can_;
    volatile float input_;
    volatile float angle_;
    volatile float vel_;
    volatile float current_;
    volatile float temp_;
};

extern GM6020 motor0;
#endif
#endif