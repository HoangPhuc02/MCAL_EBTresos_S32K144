/**
 * @file board1_main.c
 * @brief Board 1 - Error Logging System Main Application
 * @details This board receives error data from Board 2 via CAN and stores it
 * 
 * Hardware: NXP S32K144
 * AUTOSAR Version: 4.4
 * Layer: Application Layer
 */

#include "board1_app.h"
#include "can_handler.h"
#include "error_logger.h"
#include "Platform_Types.h"

/* MCAL Headers */
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Can.h"
#include "Det.h"
#include "EcuM.h"

/**
 * @brief Main function for Board 1
 */
int main(void)
{
    /* Initialize MCAL modules */
    Board1_Init();
    
    /* Initialize Error Logger */
    ErrorLogger_Init();
    
    /* Initialize CAN Handler */
    CAN_Handler_Init();
    
    /* Main application loop */
    while(1)
    {
        /* Process incoming CAN messages */
        CAN_Handler_ProcessMessages();
        
        /* Check error log status */
        ErrorLogger_CheckStatus();
        
        /* Send periodic status to Board 2 */
        Board1_SendStatus();
        
        /* Toggle status LED */
        Board1_ToggleStatusLED();
        
        /* Small delay */
        Board1_Delay(100);
    }
    
    return 0;
}

/**
 * @brief Initialize Board 1 peripherals
 */
void Board1_Init(void)
{
    /* Initialize MCU */
    Mcu_Init(&Mcu_Config);
    Mcu_InitClock(MCU_CLOCK_CONFIG_0);
    while(Mcu_GetPllStatus() != MCU_PLL_LOCKED);
    Mcu_DistributePllClock();
    
    /* Initialize Port */
    Port_Init(&Port_Config);
    
    /* Initialize DIO */
    Dio_Init(&Dio_Config);
    
    /* Initialize CAN */
    Can_Init(&Can_Config);
    Can_SetControllerMode(CAN_CONTROLLER_0, CAN_CS_STARTED);
    
    /* Initialize DET */
    Det_Init();
    
    /* Set status LED pin as output */
    Dio_WriteChannel(DIO_CHANNEL_STATUS_LED, STD_LOW);
}

/**
 * @brief Send status message to Board 2
 */
void Board1_SendStatus(void)
{
    static uint32 counter = 0;
    Can_PduType pduInfo;
    uint8 data[4];
    
    /* Prepare status data */
    data[0] = ErrorLogger_GetErrorCount() & 0xFF;
    data[1] = (ErrorLogger_GetErrorCount() >> 8) & 0xFF;
    data[2] = counter & 0xFF;
    data[3] = (counter >> 8) & 0xFF;
    
    pduInfo.sdu = data;
    pduInfo.length = 4;
    pduInfo.id = CAN_MSG_ID_STATUS_FEEDBACK;
    pduInfo.swPduHandle = 0;
    
    /* Send CAN message */
    Can_Write(CAN_HTH_STATUS, &pduInfo);
    
    counter++;
}

/**
 * @brief Toggle status LED
 */
void Board1_ToggleStatusLED(void)
{
    static Dio_LevelType ledState = STD_LOW;
    
    ledState = (ledState == STD_LOW) ? STD_HIGH : STD_LOW;
    Dio_WriteChannel(DIO_CHANNEL_STATUS_LED, ledState);
}

/**
 * @brief Simple delay function
 * @param ms Delay in milliseconds
 */
void Board1_Delay(uint32 ms)
{
    volatile uint32 i, j;
    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 8000; j++); /* Approximately 1ms at 80MHz */
    }
}
