/**
 * @file led_control.c
 * @brief LED control implementation
 */

#include "led_control.h"
#include "Dio.h"
#include "Platform_Types.h"

/* LED states */
static LED_State_Type ledRedState = LED_OFF;
static LED_State_Type ledGreenState = LED_OFF;
static LED_State_Type ledBlueState = LED_OFF;

/**
 * @brief Initialize LED Control
 */
void LED_Control_Init(void)
{
    /* Turn off all LEDs */
    Dio_WriteChannel(DIO_CHANNEL_LED_RED, STD_LOW);
    Dio_WriteChannel(DIO_CHANNEL_LED_GREEN, STD_LOW);
    Dio_WriteChannel(DIO_CHANNEL_LED_BLUE, STD_LOW);
    
    ledRedState = LED_OFF;
    ledGreenState = LED_OFF;
    ledBlueState = LED_OFF;
}

/**
 * @brief Set Red LED state
 */
void LED_Control_SetRed(LED_State_Type state)
{
    ledRedState = state;
    Dio_WriteChannel(DIO_CHANNEL_LED_RED, (state == LED_ON) ? STD_HIGH : STD_LOW);
}

/**
 * @brief Set Green LED state
 */
void LED_Control_SetGreen(LED_State_Type state)
{
    ledGreenState = state;
    Dio_WriteChannel(DIO_CHANNEL_LED_GREEN, (state == LED_ON) ? STD_HIGH : STD_LOW);
}

/**
 * @brief Set Blue LED state
 */
void LED_Control_SetBlue(LED_State_Type state)
{
    ledBlueState = state;
    Dio_WriteChannel(DIO_CHANNEL_LED_BLUE, (state == LED_ON) ? STD_HIGH : STD_LOW);
}

/**
 * @brief Toggle Red LED
 */
void LED_Control_ToggleRed(void)
{
    ledRedState = (ledRedState == LED_OFF) ? LED_ON : LED_OFF;
    LED_Control_SetRed(ledRedState);
}

/**
 * @brief Toggle Green LED
 */
void LED_Control_ToggleGreen(void)
{
    ledGreenState = (ledGreenState == LED_OFF) ? LED_ON : LED_OFF;
    LED_Control_SetGreen(ledGreenState);
}

/**
 * @brief Toggle Blue LED
 */
void LED_Control_ToggleBlue(void)
{
    ledBlueState = (ledBlueState == LED_OFF) ? LED_ON : LED_OFF;
    LED_Control_SetBlue(ledBlueState);
}

/**
 * @brief Update LED display
 */
void LED_Control_Update(void)
{
    /* Update physical LED states if needed */
    /* This can be used for PWM or other advanced LED control */
}

/**
 * @brief Set LED pattern for error indication
 */
void LED_Control_SetErrorPattern(uint8 errorCode)
{
    switch(errorCode)
    {
        case 1: /* Critical error - Red blinking fast */
            LED_Control_SetRed(LED_ON);
            LED_Control_SetGreen(LED_OFF);
            LED_Control_SetBlue(LED_OFF);
            break;
            
        case 2: /* Warning - Yellow (Red + Green) */
            LED_Control_SetRed(LED_ON);
            LED_Control_SetGreen(LED_ON);
            LED_Control_SetBlue(LED_OFF);
            break;
            
        case 3: /* Info - Blue blinking */
            LED_Control_SetRed(LED_OFF);
            LED_Control_SetGreen(LED_OFF);
            LED_Control_SetBlue(LED_ON);
            break;
            
        default: /* Normal - Green */
            LED_Control_SetRed(LED_OFF);
            LED_Control_SetGreen(LED_ON);
            LED_Control_SetBlue(LED_OFF);
            break;
    }
}

/**
 * @brief Turn off all LEDs
 */
void LED_Control_AllOff(void)
{
    LED_Control_SetRed(LED_OFF);
    LED_Control_SetGreen(LED_OFF);
    LED_Control_SetBlue(LED_OFF);
}

/**
 * @brief Turn on all LEDs
 */
void LED_Control_AllOn(void)
{
    LED_Control_SetRed(LED_ON);
    LED_Control_SetGreen(LED_ON);
    LED_Control_SetBlue(LED_ON);
}
