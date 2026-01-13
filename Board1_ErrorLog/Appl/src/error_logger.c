/**
 * @file error_logger.c
 * @brief Error logging and storage implementation
 * @layer Application Layer
 */

#include "error_logger.h"
#include "Platform_Types.h"
#include <string.h>

/* Error log buffer */
#define MAX_ERROR_LOGS      100
#define ERROR_LOG_SIZE      sizeof(ErrorLog_Type)

static ErrorLog_Type errorLogBuffer[MAX_ERROR_LOGS];
static uint16 errorLogIndex = 0;
static uint16 totalErrorCount = 0;

/**
 * @brief Initialize error logger
 */
void ErrorLogger_Init(void)
{
    errorLogIndex = 0;
    totalErrorCount = 0;
    memset(errorLogBuffer, 0, sizeof(errorLogBuffer));
}

/**
 * @brief Store error log entry
 */
void ErrorLogger_StoreError(const ErrorLog_Type* errorLog)
{
    if(errorLog != NULL)
    {
        /* Copy error log to buffer */
        memcpy(&errorLogBuffer[errorLogIndex], errorLog, ERROR_LOG_SIZE);
        
        /* Update index (circular buffer) */
        errorLogIndex++;
        if(errorLogIndex >= MAX_ERROR_LOGS)
        {
            errorLogIndex = 0;
        }
        
        totalErrorCount++;
    }
}

/**
 * @brief Get total error count
 */
uint16 ErrorLogger_GetErrorCount(void)
{
    return totalErrorCount;
}

/**
 * @brief Process CAN error message
 */
void ErrorLogger_ProcessCANError(const uint8* data, uint8 length)
{
    if(data != NULL && length >= 8)
    {
        ErrorLog_Type errorLog;
        
        /* Parse CAN data */
        errorLog.errorCode = data[0];
        errorLog.severity = data[1];
        errorLog.timestamp = ((uint32)data[2]) | 
                            ((uint32)data[3] << 8) | 
                            ((uint32)data[4] << 16) | 
                            ((uint32)data[5] << 24);
        errorLog.reserved[0] = data[6];
        errorLog.reserved[1] = data[7];
        
        /* Store error */
        ErrorLogger_StoreError(&errorLog);
    }
}

/**
 * @brief Check error logger status
 */
void ErrorLogger_CheckStatus(void)
{
    /* Check if buffer is nearly full */
    if(errorLogIndex >= (MAX_ERROR_LOGS - 10))
    {
        /* Warning: buffer almost full */
        /* Can trigger LED warning or send alert */
    }
}

/**
 * @brief Get error log by index
 */
const ErrorLog_Type* ErrorLogger_GetLog(uint16 index)
{
    if(index < MAX_ERROR_LOGS)
    {
        return &errorLogBuffer[index];
    }
    return NULL;
}

/**
 * @brief Clear all error logs
 */
void ErrorLogger_Clear(void)
{
    errorLogIndex = 0;
    totalErrorCount = 0;
    memset(errorLogBuffer, 0, sizeof(errorLogBuffer));
}
