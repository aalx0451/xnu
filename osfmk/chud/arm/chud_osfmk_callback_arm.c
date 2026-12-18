#include <mach/mach_types.h>
#include <chud/chud_xnu.h>
#include <chud/chud_xnu_private.h>

__private_extern__ void chudxnu_cancel_all_callbacks(void) {}
void *chudxnu_cpu_alloc(__unused boolean_t boot_processor)
{
    return NULL;
}
void chudxnu_cpu_free(__unused void *cp) {}

__private_extern__ kern_return_t
chudxnu_cpu_timer_callback_enter(__unused chudxnu_cpu_timer_callback_func_t func,
                                 __unused uint32_t time, __unused uint32_t units)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_cpu_timer_callback_cancel(void)
{
    return KERN_SUCCESS;
}
__private_extern__ kern_return_t chudxnu_cpu_timer_callback_cancel_all(void)
{
    return KERN_SUCCESS;
}
__private_extern__ kern_return_t
chudxnu_trap_callback_enter(__unused chudxnu_trap_callback_func_t func)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_trap_callback_cancel(void)
{
    return KERN_SUCCESS;
}
__private_extern__ kern_return_t
chudxnu_perfmon_ast_callback_enter(__unused chudxnu_perfmon_ast_callback_func_t func)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_perfmon_ast_callback_cancel(void)
{
    return KERN_SUCCESS;
}
__private_extern__ kern_return_t chudxnu_perfmon_ast_send_urgent(__unused boolean_t urgent)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t
chudxnu_interrupt_callback_enter(__unused chudxnu_interrupt_callback_func_t func)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_interrupt_callback_cancel(void)
{
    return KERN_SUCCESS;
}
__private_extern__ void chudxnu_cpu_signal_handler(void) {}
__private_extern__ kern_return_t
chudxnu_cpusig_callback_enter(__unused chudxnu_cpusig_callback_func_t func)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_cpusig_callback_cancel(void)
{
    return KERN_SUCCESS;
}
__private_extern__ kern_return_t chudxnu_cpusig_send(__unused int otherCPU,
                                                     __unused uint32_t request_code)
{
    return KERN_FAILURE;
}
