#include <mach/mach_types.h>
#include <chud/chud_xnu.h>

__private_extern__ kern_return_t chudxnu_enable_cpu(__unused int cpu, __unused boolean_t enable)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_perfmon_acquire_facility(__unused task_t task)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_perfmon_release_facility(__unused task_t task)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t
chudxnu_get_cpu_interrupt_counters(__unused int cpu, __unused interrupt_counters_t *ic)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_clear_cpu_interrupt_counters(__unused int cpu)
{
    return KERN_FAILURE;
}
