#ifndef _ARM_SETJMP_H_
#define _ARM_SETJMP_H_
typedef struct jmp_buf {
    int jmp_buf[24];
} jmp_buf_t;
#endif
