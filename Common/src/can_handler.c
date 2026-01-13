/**
 * @file can_handler.c
 * @brief CAN communication handler - Common for both boards
 */

#include "can_handler.h"
#include "Can.h"
#include "CanIf.h"
#include "Platform_Types.h"

#ifdef BOARD_BOARD1
#include "error_logger.h"
#endif

/* CAN receive buffer */
static CAN_Message_Type rxMessageBuffer[CAN_RX_BUFFER_SIZE];
static uint8 rxBufferIndex = 0;

/**
 * @brief Initialize CAN Handler
 */
void CAN_Handler_Init(void)
{
    uint8 i;
    for(i = 0; i < CAN_RX_BUFFER_SIZE; i++)
    {
        rxMessageBuffer[i].id = 0;
        rxMessageBuffer[i].dlc = 0;
    }
    rxBufferIndex = 0;
}

/**
 * @brief Process incoming CAN messages
 */
void CAN_Handler_ProcessMessages(void)
{
    /* Check for received messages */
    while(rxBufferIndex > 0)
    {
        CAN_Message_Type* msg = &rxMessageBuffer[0];
        
        /* Process based on message ID */
        switch(msg->id)
        {
#ifdef BOARD_BOARD1
            case CAN_MSG_ID_ADC_DATA:
                /* Board 1: Process ADC data from Board 2 */
                CAN_Handler_ProcessADCData(msg->data, msg->dlc);
                break;
                
            case CAN_MSG_ID_ERROR_REPORT:
                /* Board 1: Process error report from Board 2 */
                ErrorLogger_ProcessCANError(msg->data, msg->dlc);
                break;
                
            case CAN_MSG_ID_LED_STATUS:
                /* Board 1: Process LED status from Board 2 */
                CAN_Handler_ProcessLEDStatus(msg->data, msg->dlc);
                break;
#endif

#ifdef BOARD_BOARD2
            case CAN_MSG_ID_STATUS_FEEDBACK:
                /* Board 2: Process status feedback from Board 1 */
                CAN_Handler_ProcessStatusFeedback(msg->data, msg->dlc);
                break;
#endif
                
            default:
                /* Unknown message ID */
                break;
        }
        
        /* Remove processed message from buffer */
        rxBufferIndex--;
        if(rxBufferIndex > 0)
        {
            uint8 i;
            for(i = 0; i < rxBufferIndex; i++)
            {
                rxMessageBuffer[i] = rxMessageBuffer[i+1];
            }
        }
    }
}

/**
 * @brief CAN receive indication callback
 */
void CAN_Handler_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, uint8 CanDlc, const uint8* CanSduPtr)
{
    if(rxBufferIndex < CAN_RX_BUFFER_SIZE)
    {
        rxMessageBuffer[rxBufferIndex].id = CanId;
        rxMessageBuffer[rxBufferIndex].dlc = CanDlc;
        
        uint8 i;
        for(i = 0; i < CanDlc && i < 8; i++)
        {
            rxMessageBuffer[rxBufferIndex].data[i] = CanSduPtr[i];
        }
        
        rxBufferIndex++;
    }
}

#ifdef BOARD_BOARD1
/**
 * @brief Process ADC data received from Board 2
 */
void CAN_Handler_ProcessADCData(const uint8* data, uint8 length)
{
    if(data != NULL && length >= 8)
    {
        uint16 adcValue0 = ((uint16)data[1] << 8) | data[0];
        uint16 adcValue1 = ((uint16)data[3] << 8) | data[2];
        uint16 timestamp = ((uint16)data[5] << 8) | data[4];
        
        /* Verify checksum */
        uint8 checksum1 = data[0] ^ data[1] ^ data[2] ^ data[3];
        uint8 checksum2 = data[4] ^ data[5];
        
        if(checksum1 == data[6] && checksum2 == data[7])
        {
            /* Data is valid - can be logged or processed */
            (void)adcValue0;
            (void)adcValue1;
            (void)timestamp;
        }
    }
}

/**
 * @brief Process LED status from Board 2
 */
void CAN_Handler_ProcessLEDStatus(const uint8* data, uint8 length)
{
    if(data != NULL && length >= 2)
    {
        /* LED status information */
        (void)data;
    }
}
#endif

#ifdef BOARD_BOARD2
/**
 * @brief Process status feedback from Board 1
 */
void CAN_Handler_ProcessStatusFeedback(const uint8* data, uint8 length)
{
    if(data != NULL && length >= 4)
    {
        uint16 errorCount = ((uint16)data[1] << 8) | data[0];
        uint16 counter = ((uint16)data[3] << 8) | data[2];
        
        /* Process status feedback */
        (void)errorCount;
        (void)counter;
    }
}
#endif

/**
 * @brief Send CAN message
 */
Std_ReturnType CAN_Handler_SendMessage(uint32 msgId, const uint8* data, uint8 length)
{
    Can_PduType pduInfo;
    
    pduInfo.sdu = (uint8*)data;
    pduInfo.length = length;
    pduInfo.id = msgId;
    pduInfo.swPduHandle = 0;
    
    return Can_Write(0, &pduInfo);
}
