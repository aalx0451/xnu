#ifndef _ARM_ASM_H_
#define _ARM_ASM_H_

#if defined(MACH_KERNEL) || defined(_KERNEL)
    #include <gprof.h>
#endif

#ifdef ASSEMBLER
    #define ALIGN 2
#endif

#ifndef FALIGN
    #define FALIGN 2
#endif

#ifndef __NO_UNDERSCORES__
    #define LCL(x) L##x
    #define EXT(x) _##x
    #define LEXT(x) _##x:
#else
    #define LCL(x) .L##x
    #define EXT(x) x
    #define LEXT(x) \
    x:
#endif

#define Entry(x)   \
    .globl EXT(x); \
    .align FALIGN; \
    LEXT(x)

#define ENTRY(x) Entry(x)
#define ENTRY2(x, y) \
    .globl EXT(x);   \
    .globl EXT(y);   \
    .align FALIGN;   \
    LEXT(x);         \
    LEXT(y)

#define DATA(x)    \
    .globl EXT(x); \
    .align 2;      \
    LEXT(x)

#define END(x)
#define End(x)
#define ENDDATA(x)

#ifndef ASSEMBLER
    #ifndef __NO_UNDERSCORES__
        #define CC_SYM_PREFIX "_"
    #else
        #define CC_SYM_PREFIX ""
    #endif
#endif

#endif /* _ARM_ASM_H_ */
