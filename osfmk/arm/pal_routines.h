#ifndef _ARM_PAL_ROUTINES_H
#define _ARM_PAL_ROUTINES_H

#include <stdint.h>
#include <mach/boolean.h>
#include <mach/kern_return.h>
#include <mach/mach_types.h>
#include <pexpert/protos.h>
#include <pexpert/machine/protos.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef XNU_KERNEL_PRIVATE
struct pal_cpu_data {
    int _dummy;
};
struct pal_pcb {
    int _dummy;
};

typedef enum { DIRTY, VALID } pal_cache_state_t;

static inline int pal_serial_init(void)
{
    return serial_init();
}
static inline void pal_serial_putc(char c)
{
    serial_putc(c);
}
static inline int pal_serial_getc(void)
{
    return serial_getc();
}

static inline void pal_ast_check(__unused thread_t thread) {}
static inline void panic_display_pal_info(void) {}
static inline void pal_thread_terminate_self(__unused thread_t thread) {}
static inline void pal_kernel_announce(void) {}
static inline void pal_get_resource_property(const char **property_name, int *property_value)
{
    *property_name = NULL;
    *property_value = 0;
}
static inline void pal_dbg_set_task_name(__unused task_t task) {}
static inline void pal_switch_pmap(__unused thread_t thread, __unused pmap_t pmap,
                                   __unused boolean_t is64)
{
}
static inline void pal_register_cache_state(__unused thread_t thread,
                                            __unused pal_cache_state_t state)
{
}
#endif

#ifdef __cplusplus
}
#endif
#endif /* _ARM_PAL_ROUTINES_H */
