#ifndef _ARM_TASK_H_
#define _ARM_TASK_H_
#define MACHINE_TASK           \
    void *task_debug;          \
    uint32_t uexc_range_start; \
    uint32_t uexc_range_size;  \
    uint32_t uexc_handler;
#endif
