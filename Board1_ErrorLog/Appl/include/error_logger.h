/**
 * @file error_logger.h
 * @brief Error Logger Header File
 * @layer Application Layer
 */

#ifndef ERROR_LOGGER_H
#define ERROR_LOGGER_H

#include "Platform_Types.h"

/* Error Log Structure */
typedef struct
{
    uint8 errorCode;        /* Error code */
    uint8 severity;         /* Error severity (0-Critical, 1-Major, 2-Minor) */
    uint32 timestamp;       /* Timestamp in milliseconds */
    uint8 reserved[2];      /* Reserved for future use */
} ErrorLog_Type;

/* Function Prototypes */
void ErrorLogger_Init(void);
void ErrorLogger_StoreError(const ErrorLog_Type* errorLog);
uint16 ErrorLogger_GetErrorCount(void);
void ErrorLogger_ProcessCANError(const uint8* data, uint8 length);
void ErrorLogger_CheckStatus(void);
const ErrorLog_Type* ErrorLogger_GetLog(uint16 index);
void ErrorLogger_Clear(void);

#endif /* ERROR_LOGGER_H */
