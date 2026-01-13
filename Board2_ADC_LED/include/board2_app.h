/**
 * @file board2_app.h
 * @brief Board 2 Application Header
 */

#ifndef BOARD2_APP_H
#define BOARD2_APP_H

#include "Platform_Types.h"

/* Function Prototypes */
void Board2_Init(void);
void Board2_ProcessSensorData(void);
void Board2_SendADCData(void);
void Board2_CheckErrors(void);
void Board2_SendErrorReport(uint8 errorCode, uint8 severity);
void Board2_Delay(uint32 ms);

/* DIO Channel Definitions for LEDs */
#define DIO_CHANNEL_LED_RED         15u     /* PTD15 */
#define DIO_CHANNEL_LED_GREEN       16u     /* PTD16 */
#define DIO_CHANNEL_LED_BLUE        0u      /* PTD0 */

/* CAN Message IDs */
#define CAN_MSG_ID_ADC_DATA         0x100u
#define CAN_MSG_ID_ERROR_REPORT     0x101u
#define CAN_MSG_ID_STATUS_FEEDBACK  0x102u
#define CAN_MSG_ID_LED_STATUS       0x103u

/* CAN Controller and Hardware Objects */
#define CAN_CONTROLLER_0            0u
#define CAN_HTH_ADC_DATA           0u
#define CAN_HTH_ERROR_REPORT       1u

/* Error Codes */
#define ERROR_CODE_ADC_FAULT        0x01u
#define ERROR_CODE_CAN_FAULT        0x02u
#define ERROR_CODE_SENSOR_FAULT     0x03u

/* Error Severity Levels */
#define ERROR_SEVERITY_CRITICAL     0u
#define ERROR_SEVERITY_MAJOR        1u
#define ERROR_SEVERITY_MINOR        2u

#endif /* BOARD2_APP_H */
