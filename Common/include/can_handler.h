/**
 * @file can_handler.h
 * @brief CAN Communication Handler Header - Common for both boards
 */

#ifndef CAN_HANDLER_H
#define CAN_HANDLER_H

#include "Platform_Types.h"
#include "Can.h"

/* CAN Message IDs */
#define CAN_MSG_ID_ADC_DATA         0x100u
#define CAN_MSG_ID_ERROR_REPORT     0x101u
#define CAN_MSG_ID_STATUS_FEEDBACK  0x102u
#define CAN_MSG_ID_LED_STATUS       0x103u

/* CAN buffer size */
#define CAN_RX_BUFFER_SIZE         10u

/* CAN Message Type */
typedef struct
{
    uint32 id;
    uint8 dlc;
    uint8 data[8];
} CAN_Message_Type;

/* Function Prototypes */
void CAN_Handler_Init(void);
void CAN_Handler_ProcessMessages(void);
void CAN_Handler_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, uint8 CanDlc, const uint8* CanSduPtr);
Std_ReturnType CAN_Handler_SendMessage(uint32 msgId, const uint8* data, uint8 length);

/* Board specific functions */
#ifdef BOARD_BOARD1
void CAN_Handler_ProcessADCData(const uint8* data, uint8 length);
void CAN_Handler_ProcessLEDStatus(const uint8* data, uint8 length);
#endif

#ifdef BOARD_BOARD2
void CAN_Handler_ProcessStatusFeedback(const uint8* data, uint8 length);
#endif

#endif /* CAN_HANDLER_H */
