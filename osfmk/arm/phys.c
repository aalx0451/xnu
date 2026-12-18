#include <string.h>
#include <mach/vm_param.h>
#include <vm/pmap.h>
#include <arm/pmap.h>
#include <arm/misc_protos.h>
#include <machine/machine_routines.h>

extern void bcopy(const void *, void *, size_t);
extern void bzero(void *, size_t);

void pmap_zero_page(ppnum_t pn)
{
    vm_offset_t va = ml_static_ptovirt(arm_ptob(pn));
    bzero((void *)va, PAGE_SIZE);
}

void pmap_zero_part_page(ppnum_t pn, vm_offset_t offset, vm_size_t len)
{
    vm_offset_t va = ml_static_ptovirt(arm_ptob(pn));
    bzero((void *)(va + offset), len);
}

void pmap_copy_page(ppnum_t src, ppnum_t dst)
{
    vm_offset_t sva = ml_static_ptovirt(arm_ptob(src));
    vm_offset_t dva = ml_static_ptovirt(arm_ptob(dst));
    bcopy((const void *)sva, (void *)dva, PAGE_SIZE);
}

void pmap_copy_part_page(ppnum_t src, vm_offset_t src_offset, ppnum_t dst, vm_offset_t dst_offset,
                         vm_size_t len)
{
    vm_offset_t sva = ml_static_ptovirt(arm_ptob(src)) + src_offset;
    vm_offset_t dva = ml_static_ptovirt(arm_ptob(dst)) + dst_offset;
    bcopy((const void *)sva, (void *)dva, len);
}

void pmap_copy_part_lpage(vm_offset_t src, ppnum_t dst, vm_offset_t dst_offset, vm_size_t len)
{
    vm_offset_t dva = ml_static_ptovirt(arm_ptob(dst)) + dst_offset;
    bcopy((const void *)src, (void *)dva, len);
}

void pmap_copy_part_rpage(ppnum_t src, vm_offset_t src_offset, vm_offset_t dst, vm_size_t len)
{
    vm_offset_t sva = ml_static_ptovirt(arm_ptob(src)) + src_offset;
    bcopy((const void *)sva, (void *)dst, len);
}

void bzero_phys(addr64_t phys_address, uint32_t length)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)phys_address);
    bzero((void *)va, length);
}

void bzero_phys_nc(addr64_t phys_address, uint32_t length)
{
    bzero_phys(phys_address, length);
}

void bcopy_phys(addr64_t from, addr64_t to, vm_size_t nbytes)
{
    vm_offset_t sva = ml_static_ptovirt((vm_offset_t)from);
    vm_offset_t dva = ml_static_ptovirt((vm_offset_t)to);
    bcopy((const void *)sva, (void *)dva, nbytes);
}

void ml_copy_phys(addr64_t from, addr64_t to, vm_size_t nbytes)
{
    bcopy_phys(from, to, nbytes);
}

int apply_func_phys(addr64_t src64, vm_size_t bytes,
                    int (*func)(void *buffer, vm_size_t bytes, void *arg), void *arg)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)src64);
    return func((void *)va, bytes, arg);
}

void fillPage(ppnum_t pa, unsigned int fill)
{
    uint32_t *p = (uint32_t *)ml_static_ptovirt(arm_ptob(pa));
    for (unsigned int i = 0; i < PAGE_SIZE / sizeof(uint32_t); i++)
        p[i] = fill;
}
