/**
 * @file led_control.h
 * @brief LED Control Header File
 */

#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include "Platform_Types.h"

/* LED State Type */
typedef enum
{
    LED_OFF = 0,
    LED_ON = 1
} LED_State_Type;

/* Function Prototypes */
void LED_Control_Init(void);
void LED_Control_SetRed(LED_State_Type state);
void LED_Control_SetGreen(LED_State_Type state);
void LED_Control_SetBlue(LED_State_Type state);
void LED_Control_ToggleRed(void);
void LED_Control_ToggleGreen(void);
void LED_Control_ToggleBlue(void);
void LED_Control_Update(void);
void LED_Control_SetErrorPattern(uint8 errorCode);
void LED_Control_AllOff(void);
void LED_Control_AllOn(void);

#endif /* LED_CONTROL_H */
