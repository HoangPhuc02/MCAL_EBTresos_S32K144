/**
 * @file adc_handler.c
 * @brief ADC reading and processing implementation
 */

#include "adc_handler.h"
#include "Adc.h"
#include "Platform_Types.h"

/* ADC value storage */
static uint16 adcValues[ADC_NUM_CHANNELS];
static boolean adcError = FALSE;

/**
 * @brief Initialize ADC Handler
 */
void ADC_Handler_Init(void)
{
    uint8 i;
    for(i = 0; i < ADC_NUM_CHANNELS; i++)
    {
        adcValues[i] = 0;
    }
    adcError = FALSE;
}

/**
 * @brief Read all ADC sensors
 */
void ADC_Handler_ReadSensors(void)
{
    Adc_StatusType adcStatus;
    
    /* Start ADC group conversion */
    Adc_StartGroupConversion(ADC_GROUP_SENSORS);
    
    /* Wait for conversion complete */
    do
    {
        adcStatus = Adc_GetGroupStatus(ADC_GROUP_SENSORS);
    } while(adcStatus == ADC_BUSY);
    
    /* Check for errors */
    if(adcStatus == ADC_COMPLETED)
    {
        /* Read results */
        Adc_ValueGroupType results[ADC_NUM_CHANNELS];
        Adc_ReadGroup(ADC_GROUP_SENSORS, results);
        
        /* Store values */
        adcValues[0] = results[0];
        adcValues[1] = results[1];
        
        adcError = FALSE;
    }
    else
    {
        adcError = TRUE;
    }
}

/**
 * @brief Get ADC value by channel
 */
uint16 ADC_Handler_GetValue(uint8 channel)
{
    if(channel < ADC_NUM_CHANNELS)
    {
        return adcValues[channel];
    }
    return 0;
}

/**
 * @brief Check if ADC has error
 */
boolean ADC_Handler_HasError(void)
{
    return adcError;
}

/**
 * @brief Get scaled ADC value (0-100%)
 */
uint8 ADC_Handler_GetScaledValue(uint8 channel)
{
    if(channel < ADC_NUM_CHANNELS)
    {
        /* Convert 12-bit ADC value (0-4095) to percentage (0-100) */
        uint32 scaled = ((uint32)adcValues[channel] * 100) / 4095;
        return (uint8)scaled;
    }
    return 0;
}

/**
 * @brief Read single ADC channel
 */
uint16 ADC_Handler_ReadChannel(uint8 channel)
{
    if(channel < ADC_NUM_CHANNELS)
    {
        return adcValues[channel];
    }
    return 0;
}
