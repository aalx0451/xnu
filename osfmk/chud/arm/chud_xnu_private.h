#ifndef _ARM_CHUD_XNU_PRIVATE_H_
#define _ARM_CHUD_XNU_PRIVATE_H_
#include <mach/mach_types.h>
typedef struct chudcpu_data {
    int _dummy;
} chudcpu_data_t;
extern void *chudxnu_cpu_alloc(boolean_t boot_processor);
extern void chudxnu_cpu_free(void *cp);
__private_extern__ void chudxnu_cpu_signal_handler(void);
#endif
