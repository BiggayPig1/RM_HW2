/**
 *******************************************************************************
 * @file      :HW_can.hpp
 * @brief     :
 * @history   :
 *  Version     Date            Author          Note
 *  V1.0.0      yyyy-mm-dd      <author>        1。<note>
 *******************************************************************************
 * @attention :
 *******************************************************************************
 *  Copyright (c) 2025 Hello World Team,Zhejiang University.
 *  All Rights Reserved.
 *******************************************************************************
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _HW_CAN_H_
#define _HW_CAN_H_
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can.h"
#include "GM6020.hpp"

/* Exported macro ------------------------------------------------------------*/
extern uint8_t txDataCAN1a[];
extern uint8_t txDataCAN1b[];
extern uint32_t can_rec_times;
extern uint32_t can_success_times;
extern uint32_t can_receive_data;
extern uint32_t pTxMailbox;

/* Exported types ------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

void CanFilter_Init(CAN_HandleTypeDef *hcan);

#ifdef __cplusplus
}
#endif

void CAN_Send_Msg(CAN_HandleTypeDef *hcan, uint8_t *msg, uint32_t id,
                  uint8_t len);
#endif /* _HW_CAN_H_ */
