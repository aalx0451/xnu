#include <mach/mach_types.h>
#include <chud/chud_xnu.h>

__private_extern__ kern_return_t chudxnu_thread_get_state(__unused thread_t thread,
                                                          __unused thread_flavor_t flavor,
                                                          __unused thread_state_t tstate,
                                                          __unused mach_msg_type_number_t *count,
                                                          __unused boolean_t user_only)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_thread_set_state(__unused thread_t thread,
                                                          __unused thread_flavor_t flavor,
                                                          __unused thread_state_t tstate,
                                                          __unused mach_msg_type_number_t count,
                                                          __unused boolean_t user_only)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_task_read(__unused task_t task, __unused void *kernaddr,
                                                   __unused uint64_t usraddr,
                                                   __unused vm_size_t size)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_task_write(__unused task_t task,
                                                    __unused uint64_t useraddr,
                                                    __unused void *kernaddr,
                                                    __unused vm_size_t size)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t
chudxnu_kern_read(__unused void *dstaddr, __unused vm_offset_t srcaddr, __unused vm_size_t size)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_kern_write(__unused vm_offset_t dstaddr,
                                                    __unused void *srcaddr, __unused vm_size_t size)
{
    return KERN_FAILURE;
}
__private_extern__ kern_return_t chudxnu_thread_get_callstack64(__unused thread_t thread,
                                                                __unused uint64_t *callStack,
                                                                mach_msg_type_number_t *count,
                                                                __unused boolean_t user_only)
{
    if (count)
        *count = 0;
    return KERN_SUCCESS;
}
