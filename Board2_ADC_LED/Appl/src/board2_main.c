/**
 * @file board2_main.c
 * @brief Board 2 - ADC Sensor & LED Control Main Application
 * @details This board reads ADC values and controls LEDs, sends data via CAN
 * 
 * Hardware: NXP S32K144
 * AUTOSAR Version: 4.4
 * Layer: Application Layer
 */

#include "board2_app.h"
#include "can_handler.h"
#include "adc_handler.h"
#include "led_control.h"
#include "Platform_Types.h"

/* MCAL Headers */
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Adc.h"
#include "Can.h"
#include "Gpt.h"
#include "Det.h"

/**
 * @brief Main function for Board 2
 */
int main(void)
{
    /* Initialize MCAL modules */
    Board2_Init();
    
    /* Initialize ADC Handler */
    ADC_Handler_Init();
    
    /* Initialize LED Control */
    LED_Control_Init();
    
    /* Initialize CAN Handler */
    CAN_Handler_Init();
    
    /* Main application loop */
    while(1)
    {
        /* Read ADC values */
        ADC_Handler_ReadSensors();
        
        /* Process ADC data and determine LED state */
        Board2_ProcessSensorData();
        
        /* Send ADC data via CAN */
        Board2_SendADCData();
        
        /* Update LED status */
        LED_Control_Update();
        
        /* Check for errors */
        Board2_CheckErrors();
        
        /* Small delay */
        Board2_Delay(50);
    }
    
    return 0;
}

/**
 * @brief Initialize Board 2 peripherals
 */
void Board2_Init(void)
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
    
    /* Initialize ADC */
    Adc_Init(&Adc_Config);
    
    /* Initialize CAN */
    Can_Init(&Can_Config);
    Can_SetControllerMode(CAN_CONTROLLER_0, CAN_CS_STARTED);
    
    /* Initialize GPT (for timing) */
    Gpt_Init(&Gpt_Config);
    
    /* Initialize DET */
    Det_Init();
}

/**
 * @brief Process sensor data and control LEDs
 */
void Board2_ProcessSensorData(void)
{
    uint16 adcValue0 = ADC_Handler_GetValue(ADC_CHANNEL_0);
    uint16 adcValue1 = ADC_Handler_GetValue(ADC_CHANNEL_1);
    
    /* Example: Control LEDs based on ADC values */
    /* ADC value range: 0-4095 (12-bit) */
    
    if(adcValue0 < 1365)  /* 0-33% */
    {
        LED_Control_SetGreen(LED_ON);
        LED_Control_SetRed(LED_OFF);
    }
    else if(adcValue0 < 2730)  /* 33-66% */
    {
        LED_Control_SetGreen(LED_ON);
        LED_Control_SetRed(LED_ON);  /* Yellow */
    }
    else  /* 66-100% */
    {
        LED_Control_SetGreen(LED_OFF);
        LED_Control_SetRed(LED_ON);
    }
    
    /* Blue LED blinks on CAN activity */
    static uint8 blinkCounter = 0;
    blinkCounter++;
    if(blinkCounter >= 10)
    {
        LED_Control_ToggleBlue();
        blinkCounter = 0;
    }
}

/**
 * @brief Send ADC data via CAN
 */
void Board2_SendADCData(void)
{
    Can_PduType pduInfo;
    uint8 data[8];
    static uint16 timestamp = 0;
    
    uint16 adcValue0 = ADC_Handler_GetValue(ADC_CHANNEL_0);
    uint16 adcValue1 = ADC_Handler_GetValue(ADC_CHANNEL_1);
    
    /* Prepare ADC data */
    data[0] = adcValue0 & 0xFF;
    data[1] = (adcValue0 >> 8) & 0xFF;
    data[2] = adcValue1 & 0xFF;
    data[3] = (adcValue1 >> 8) & 0xFF;
    data[4] = timestamp & 0xFF;
    data[5] = (timestamp >> 8) & 0xFF;
    
    /* Calculate simple checksum */
    data[6] = data[0] ^ data[1] ^ data[2] ^ data[3];
    data[7] = data[4] ^ data[5];
    
    pduInfo.sdu = data;
    pduInfo.length = 8;
    pduInfo.id = CAN_MSG_ID_ADC_DATA;
    pduInfo.swPduHandle = 0;
    
    /* Send CAN message */
    Can_Write(CAN_HTH_ADC_DATA, &pduInfo);
    
    timestamp++;
}

/**
 * @brief Check for errors and report to Board 1
 */
void Board2_CheckErrors(void)
{
    static uint32 errorCheckTimer = 0;
    
    errorCheckTimer++;
    
    /* Check every 1000 cycles */
    if(errorCheckTimer >= 1000)
    {
        errorCheckTimer = 0;
        
        /* Example: Check ADC error */
        if(ADC_Handler_HasError())
        {
            Board2_SendErrorReport(ERROR_CODE_ADC_FAULT, ERROR_SEVERITY_MAJOR);
        }
    }
}

/**
 * @brief Send error report to Board 1
 */
void Board2_SendErrorReport(uint8 errorCode, uint8 severity)
{
    Can_PduType pduInfo;
    uint8 data[8];
    static uint32 timestamp = 0;
    
    /* Prepare error report */
    data[0] = errorCode;
    data[1] = severity;
    data[2] = timestamp & 0xFF;
    data[3] = (timestamp >> 8) & 0xFF;
    data[4] = (timestamp >> 16) & 0xFF;
    data[5] = (timestamp >> 24) & 0xFF;
    data[6] = 0;  /* Reserved */
    data[7] = 0;  /* Reserved */
    
    pduInfo.sdu = data;
    pduInfo.length = 8;
    pduInfo.id = CAN_MSG_ID_ERROR_REPORT;
    pduInfo.swPduHandle = 1;
    
    /* Send CAN message */
    Can_Write(CAN_HTH_ERROR_REPORT, &pduInfo);
    
    timestamp++;
}

/**
 * @brief Simple delay function
 * @param ms Delay in milliseconds
 */
void Board2_Delay(uint32 ms)
{
    volatile uint32 i, j;
    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 8000; j++); /* Approximately 1ms at 80MHz */
    }
}
