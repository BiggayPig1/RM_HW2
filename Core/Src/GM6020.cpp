/*
 * @Author: BiggayPig1 2443785165@qq.com
 * @Date: 2025-10-20 16:23:08
 * @LastEditors: BiggayPig1 2443785165@qq.com
 * @LastEditTime: 2025-10-25 16:59:19
 * @FilePath: \HW2\Core\Src\GM6020.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "GM6020.hpp"

GM6020::GM6020(uint32_t id, CAN_HandleTypeDef* can)
    : id_(id), can_(can) {}

GM6020::~GM6020() = default;

uint32_t GM6020::txId(void) {
    if(id_ < 5) return 0x1FE;
    else if(id_ > 4 && id_ < 8) return 0x2FE;
    else return 0x0;
}

uint32_t GM6020::rxId(void) {
    if(id_ < 8) return 0x204 + id_;
    else return 0x0;
}

float GM6020::angle(void) {
    return angle_;
}
float GM6020::vel(void) {
    return vel_;
}
float GM6020::current(void) {
    return current_;
}
float GM6020::temp(void) {
    return temp_;
}

void GM6020::setInput(float current) {
    if (current > 3.0f) current = 3.0f;
    if (current < -3.0f) current = -3.0f;
    input_ = current;

    uint8_t* txBuf = nullptr;

    if (id_ <= 3) {
        txBuf = txDataCAN1a;
    } else if (id_ >= 4 && id_ <= 7) {
        txBuf = txDataCAN1b;
    } else {
        return;
    }

    encode(txBuf);

    CAN_Send_Msg(can_, txBuf, txId(), 8);
}

float GM6020::getAngle(void) {
    return angle_;
}

bool GM6020::encode(uint8_t* data) {
    if(id_ > 7) return false;

    uint32_t index = (id_ - 1) % 4 * 2;
    int16_t input_scaled = (int16_t) (input_ / 3.0f * 16384);
    data[index] = (uint8_t) (input_scaled >> 8) & 0xFF;
    data[index + 1] = (uint8_t) (input_scaled & 0xFF);

    return true;
}

bool GM6020::decode(uint8_t* data) {
    if(id_ > 7) return false;

    int16_t angle_raw = (data[0] << 8) | data[1];

    volatile float& angle_ref = angle_;
    volatile float& vel_ref = vel_;
    volatile float& current_ref = current_;
    volatile float& temp_ref = temp_;

    angle_ref = angle_raw * 360.0f / 8192.0f;

    int16_t vel_raw = (data[2] << 8) | data[3];
    vel_ref = 6.0f * vel_raw;

    int16_t current_raw = (data[4] << 8) | data[5];
    current_ref = current_raw / 16384.0f * 3.0f;

    temp_ref = (float) data[6];

    return true;
}