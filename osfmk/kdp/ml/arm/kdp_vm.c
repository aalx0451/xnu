#include <string.h>
#include <mach/mach_types.h>
#include <mach/vm_types.h>
#include <kdp/kdp_internal.h>
#include <arm/pmap.h>
#include <machine/machine_routines.h>

size_t kern_collectth_state_size(void);
void kern_collectth_state(thread_t thread, void *buffer, size_t size);
int kern_dump(void);

size_t kern_collectth_state_size(void)
{
    return sizeof(arm_thread_state_t);
}

void kern_collectth_state(__unused thread_t thread, void *buffer, size_t size)
{
    if (buffer != NULL && size > 0)
        bzero(buffer, size);
}

mach_vm_size_t kdp_machine_vm_read(mach_vm_address_t src, caddr_t dst, mach_vm_size_t len)
{
    if (src == 0 || dst == NULL || len == 0)
        return 0;
    return (mach_vm_size_t)ml_nofault_copy((vm_offset_t)src, (vm_offset_t)dst, (vm_size_t)len);
}

mach_vm_size_t kdp_machine_phys_read(kdp_readphysmem64_req_t *rq, caddr_t dst,
                                     __unused uint16_t lcpu)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)rq->address);
    if (va == 0 || dst == NULL || rq->nbytes == 0)
        return 0;
    return (mach_vm_size_t)ml_nofault_copy(va, (vm_offset_t)dst, (vm_size_t)rq->nbytes);
}

mach_vm_size_t kdp_machine_vm_write(caddr_t src, mach_vm_address_t dst, mach_vm_size_t len)
{
    if (src == NULL || dst == 0 || len == 0)
        return 0;
    return (mach_vm_size_t)ml_nofault_copy((vm_offset_t)src, (vm_offset_t)dst, (vm_size_t)len);
}

mach_vm_size_t kdp_machine_phys_write(kdp_writephysmem64_req_t *rq, caddr_t src,
                                      __unused uint16_t lcpu)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)rq->address);
    if (va == 0 || src == NULL || rq->nbytes == 0)
        return 0;
    return (mach_vm_size_t)ml_nofault_copy((vm_offset_t)src, va, (vm_size_t)rq->nbytes);
}

int kdp_machine_ioport_read(__unused kdp_readioport_req_t *rq, __unused caddr_t data,
                            __unused uint16_t lcpu)
{
    return KDPERR_BAD_NBYTES;
}

int kdp_machine_ioport_write(__unused kdp_writeioport_req_t *rq, __unused caddr_t data,
                             __unused uint16_t lcpu)
{
    return KDPERR_BAD_NBYTES;
}

int kdp_machine_msr64_read(__unused kdp_readmsr64_req_t *rq, __unused caddr_t data,
                           __unused uint16_t lcpu)
{
    return KDPERR_BAD_NBYTES;
}

int kdp_machine_msr64_write(__unused kdp_writemsr64_req_t *rq, __unused caddr_t data,
                            __unused uint16_t lcpu)
{
    return KDPERR_BAD_NBYTES;
}

int kern_dump(void)
{
    return -1;
}

void kdp_machine_init(void) {}
