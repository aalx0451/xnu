#ifndef _MACH_ARM_SDT_ISA_H
#define _MACH_ARM_SDT_ISA_H

#define DTRACE_STRINGIFY(s) #s
#define DTRACE_TOSTRING(s) DTRACE_STRINGIFY(s)

#define DTRACE_NOPS "nop\n\t"
#define ARG1_EXTENT 1
#define ARGS2_EXTENT 2
#define ARGS3_EXTENT 4
#define ARGS4_EXTENT 4
#define ARGS5_EXTENT 8
#define ARGS6_EXTENT 8
#define ARGS7_EXTENT 8
#define ARGS8_EXTENT 8
#define ARGS9_EXTENT 12
#define ARGS10_EXTENT 12

#define DTRACE_CALL0ARGS(p, n)
#define DTRACE_CALL1ARG(p, n)
#define DTRACE_CALL2ARGS(p, n)
#define DTRACE_CALL3ARGS(p, n)
#define DTRACE_CALL4ARGS(p, n)
#define DTRACE_CALL5ARGS(p, n)
#define DTRACE_CALL6ARGS(p, n)
#define DTRACE_CALL7ARGS(p, n)
#define DTRACE_CALL8ARGS(p, n)
#define DTRACE_CALL9ARGS(p, n)
#define DTRACE_CALL10ARGS(p, n)

#endif /* _MACH_ARM_SDT_ISA_H */
