/**
 * @file adc_handler.h
 * @brief ADC Handler Header File
 */

#ifndef ADC_HANDLER_H
#define ADC_HANDLER_H

#include "Platform_Types.h"

/* ADC Configuration */
#define ADC_NUM_CHANNELS        2u
#define ADC_CHANNEL_0          0u      /* PTB0 - Analog input similar to steering wheel */
#define ADC_CHANNEL_1          1u      /* Additional analog input */

/* ADC Group */
#define ADC_GROUP_SENSORS      0u

/* Function Prototypes */
void ADC_Handler_Init(void);
void ADC_Handler_ReadSensors(void);
uint16 ADC_Handler_GetValue(uint8 channel);
boolean ADC_Handler_HasError(void);
uint8 ADC_Handler_GetScaledValue(uint8 channel);
uint16 ADC_Handler_ReadChannel(uint8 channel);

#endif /* ADC_HANDLER_H */
