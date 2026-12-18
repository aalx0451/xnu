#include <mach/vm_param.h>
#include <vm/pmap.h>
#include <vm/vm_kern.h>
#include <vm/vm_map.h>
#include <arm/pmap.h>
#include <arm/io_map_entries.h>
#include <machine/machine_routines.h>

extern vm_offset_t virtual_avail;
extern vm_offset_t virtual_end;

vm_offset_t io_map(vm_map_offset_t phys_addr, vm_size_t size, unsigned int flags)
{
    vm_offset_t start;
    vm_offset_t offset = (vm_offset_t)(phys_addr & PAGE_MASK);
    vm_map_offset_t pa = trunc_page_64(phys_addr);
    vm_size_t map_size = round_page(size + offset);

    if (kernel_map == VM_MAP_NULL) {
        start = virtual_avail;
        virtual_avail += map_size;
        (void)pmap_map_bd(start, pa, pa + map_size, VM_PROT_READ | VM_PROT_WRITE, flags);
    } else {
        (void)kmem_alloc_pageable(kernel_map, &start, map_size);
        (void)pmap_map(start, pa, pa + map_size, VM_PROT_READ | VM_PROT_WRITE, flags);
    }
    return start + offset;
}

vm_offset_t io_map_spec(vm_map_offset_t phys_addr, vm_size_t size, unsigned int flags)
{
    return io_map(phys_addr, size, flags);
}

vm_offset_t ml_io_map(vm_offset_t phys_addr, vm_size_t size)
{
    return io_map((vm_map_offset_t)phys_addr, size, VM_WIMG_IO);
}

vm_offset_t ml_io_map_wcomb(vm_offset_t phys_addr, vm_size_t size);
vm_offset_t ml_io_map_wcomb(vm_offset_t phys_addr, vm_size_t size)
{
    return io_map((vm_map_offset_t)phys_addr, size, VM_WIMG_WCOMB);
}
