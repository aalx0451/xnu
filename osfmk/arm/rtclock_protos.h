#ifndef _ARM_RTCLOCK_PROTOS_H_
#define _ARM_RTCLOCK_PROTOS_H_

#include <stdint.h>

typedef struct {
    uint32_t (*tbd_fiq_handler)(void);
    uint64_t (*tbd_get_timebase)(void);
    uint32_t (*tbd_get_decrementer)(void);
    void (*tbd_set_decrementer)(uint32_t);
} tbd_ops_t;

typedef struct pal_rtc_nanotime {
    uint64_t tsc_base;
    uint64_t ns_base;
    uint32_t scale;
    uint32_t shift;
    uint32_t generation;
    uint32_t _pad;
} pal_rtc_nanotime_t;

extern void rtclock_intr(unsigned int device);
extern uint64_t rtclock_decrementer_autodock(void);

#endif /* _ARM_RTCLOCK_PROTOS_H_ */
