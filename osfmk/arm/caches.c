#include <mach/vm_types.h>
#include <vm/pmap.h>
#include <arm/pmap.h>
#include <arm/proc_reg.h>
#include <arm/misc_protos.h>
#include <machine/machine_routines.h>

extern void invalidate_icache_all(void);
extern void invalidate_icache_va(vm_offset_t addr, unsigned cnt);
extern void flush_dcache_va(vm_offset_t addr, unsigned cnt);
extern void clean_dcache_va(vm_offset_t addr, unsigned cnt);

void invalidate_icache(vm_offset_t addr, unsigned cnt, int phys)
{
    if (phys) {
        addr = ml_static_ptovirt(addr);
    }
    if (addr == 0 || cnt >= 32768U) {
        invalidate_icache_all();
        return;
    }
    invalidate_icache_va(addr, cnt);
}

void flush_dcache(vm_offset_t addr, unsigned count, int phys)
{
    if (phys) {
        addr = ml_static_ptovirt(addr);
    }
    if (addr != 0 && count != 0)
        flush_dcache_va(addr, count);
}

void cache_flush_page_phys(ppnum_t pa)
{
    vm_offset_t va = ml_static_ptovirt(arm_ptob(pa));
    if (va != 0) {
        flush_dcache_va(va, PAGE_SIZE);
        invalidate_icache_va(va, PAGE_SIZE);
    }
}

void dcache_incoherent_io_flush64(addr64_t pa, unsigned int count)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)pa);
    if (va != 0 && count != 0)
        flush_dcache_va(va, count);
}

void dcache_incoherent_io_store64(addr64_t pa, unsigned int count)
{
    vm_offset_t va = ml_static_ptovirt((vm_offset_t)pa);
    if (va != 0 && count != 0)
        clean_dcache_va(va, count);
}

void flush_dcache64(addr64_t addr, unsigned count, int phys);
void flush_dcache64(addr64_t addr, unsigned count, int phys)
{
    flush_dcache((vm_offset_t)addr, count, phys);
}

void invalidate_icache64(addr64_t addr, unsigned cnt, int phys);
void invalidate_icache64(addr64_t addr, unsigned cnt, int phys)
{
    invalidate_icache((vm_offset_t)addr, cnt, phys);
}
