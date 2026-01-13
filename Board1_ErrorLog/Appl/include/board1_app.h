/**
 * @file board1_app.h
 * @brief Board 1 Application Header
 * @layer Application Layer
 */

#ifndef BOARD1_APP_H
#define BOARD1_APP_H

#include "Platform_Types.h"

/* Function Prototypes */
void Board1_Init(void);
void Board1_SendStatus(void);
void Board1_ToggleStatusLED(void);
void Board1_Delay(uint32 ms);

/* DIO Channel Definitions */
#define DIO_CHANNEL_STATUS_LED      15u     /* PTD15 */

/* CAN Message IDs */
#define CAN_MSG_ID_ADC_DATA         0x100u
#define CAN_MSG_ID_ERROR_REPORT     0x101u
#define CAN_MSG_ID_STATUS_FEEDBACK  0x102u
#define CAN_MSG_ID_LED_STATUS       0x103u

/* CAN Controller */
#define CAN_CONTROLLER_0            0u
#define CAN_HTH_STATUS             0u

#endif /* BOARD1_APP_H */
