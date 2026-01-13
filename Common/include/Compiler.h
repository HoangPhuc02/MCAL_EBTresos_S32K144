/**
 * @file Compiler.h
 * @brief AUTOSAR Compiler Abstraction
 */

#ifndef COMPILER_H
#define COMPILER_H

/* Compiler vendor ID */
#define COMPILER_VENDOR_ID    1u

/* Memory and pointer classes */
#define AUTOMATIC
#define STATIC      static
#define TYPEDEF     typedef

/* Function attributes */
#define FUNC(rettype, memclass)                 rettype
#define FUNC_P2CONST(rettype, ptrclass, memclass)   const rettype *
#define FUNC_P2VAR(rettype, ptrclass, memclass)     rettype *

/* Pointer to constant */
#define P2CONST(ptrtype, memclass, ptrclass)    const ptrtype *
#define CONSTP2CONST(ptrtype, memclass, ptrclass)   const ptrtype * const

/* Pointer to variable */
#define P2VAR(ptrtype, memclass, ptrclass)      ptrtype *
#define CONSTP2VAR(ptrtype, memclass, ptrclass)     ptrtype * const

/* Constant */
#define CONST(consttype, memclass)              const consttype
#define VAR(vartype, memclass)                  vartype

/* Inline */
#define INLINE      inline

/* Local inline */
#define LOCAL_INLINE    static inline

#endif /* COMPILER_H */
