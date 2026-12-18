#ifndef _ARCH_ARM_ASM_HELP_H_
#define _ARCH_ARM_ASM_HELP_H_

#ifdef __ASSEMBLER__

    #define ALIGN .align 2
    #define TEXT .text
    #define DATA .data

    #define LEAF(name, localvarsize) \
        .globl name;                 \
        ALIGN;                       \
    name:

    #define NESTED(name, localvarsize) LEAF(name, localvarsize)
    #define LABEL(name) \
        .globl name;    \
    name:
    #define END(name)
    #define EXPORT(name) \
        .globl name;     \
    name:
    #define BSS(name, size) .comm name, size

#endif /* __ASSEMBLER__ */
#endif /* _ARCH_ARM_ASM_HELP_H_ */
