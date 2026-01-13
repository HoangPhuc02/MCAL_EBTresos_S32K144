/**
 * @file Platform_Types.h
 * @brief AUTOSAR Platform Types - Common definitions
 */

#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

/* AUTOSAR Standard Types */
typedef unsigned char       boolean;
typedef signed char         sint8;
typedef unsigned char       uint8;
typedef signed short        sint16;
typedef unsigned short      uint16;
typedef signed long         sint32;
typedef unsigned long       uint32;
typedef signed long long    sint64;
typedef unsigned long long  uint64;
typedef float               float32;
typedef double              float64;

/* Boolean values */
#ifndef TRUE
#define TRUE    ((boolean)1)
#endif

#ifndef FALSE
#define FALSE   ((boolean)0)
#endif

/* NULL pointer */
#ifndef NULL
#define NULL    ((void*)0)
#endif

/* Standard return type */
typedef uint8 Std_ReturnType;

#define E_OK        ((Std_ReturnType)0)
#define E_NOT_OK    ((Std_ReturnType)1)

/* Standard level type */
#define STD_LOW     0x00u
#define STD_HIGH    0x01u

#define STD_IDLE    0x00u
#define STD_ACTIVE  0x01u

#define STD_OFF     0x00u
#define STD_ON      0x01u

/* CPU types */
#define CPU_TYPE_8      8
#define CPU_TYPE_16     16
#define CPU_TYPE_32     32
#define CPU_TYPE_64     64

#define CPU_TYPE        CPU_TYPE_32

/* Bit order */
#define MSB_FIRST       0
#define LSB_FIRST       1

#define CPU_BIT_ORDER   LSB_FIRST

/* Byte order */
#define HIGH_BYTE_FIRST     0
#define LOW_BYTE_FIRST      1

#define CPU_BYTE_ORDER  LOW_BYTE_FIRST

#endif /* PLATFORM_TYPES_H */
