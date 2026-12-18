#ifdef KERNEL_PRIVATE
    #ifndef _ARM_PMAP_H_
        #define _ARM_PMAP_H_

        #ifndef ASSEMBLER

            #include <platforms.h>
            #include <mach/kern_return.h>
            #include <mach/machine/vm_types.h>
            #include <mach/vm_prot.h>
            #include <mach/vm_statistics.h>
            #include <mach/machine/vm_param.h>
            #include <kern/kern_types.h>
            #include <kern/thread.h>
            #include <kern/lock.h>
            #include <arm/proc_reg.h>
            #include <vm/vm_page.h>

typedef uint32_t tt_entry_t;
typedef uint32_t pt_entry_t;
typedef uint32_t pmap_paddr_t;

            #define TT_ENTRY_NULL ((tt_entry_t *)0)
            #define PT_ENTRY_NULL ((pt_entry_t *)0)

            #define VM_WIMG_COPYBACK VM_MEM_COHERENT
            #define VM_WIMG_COPYBACKLW VM_WIMG_COPYBACK
            #define VM_WIMG_DEFAULT VM_MEM_COHERENT
            #define VM_WIMG_IO (VM_MEM_COHERENT | VM_MEM_NOT_CACHEABLE | VM_MEM_GUARDED)
            #define VM_WIMG_WTHRU (VM_MEM_WRITE_THROUGH | VM_MEM_COHERENT | VM_MEM_GUARDED)
            #define VM_WIMG_WCOMB (VM_MEM_NOT_CACHEABLE | VM_MEM_COHERENT)
            #define VM_WIMG_INNERWBACK VM_MEM_COHERENT

            #define PMAP_DEFAULT_CACHE 0
            #define PMAP_INHIBIT_CACHE 1
            #define PMAP_GUARDED_CACHE 2
            #define PMAP_ACTIVATE_CACHE 4
            #define PMAP_NO_GUARD_CACHE 8

            #define SUPERPAGE_NBASEPAGES 1

struct pmap {
    decl_simple_lock_data(, lock) tt_entry_t *tte;
    pmap_paddr_t ttep;
    vm_map_offset_t min;
    vm_map_offset_t max;
    uint32_t asid;
    struct pmap_statistics stats;
    int ref_count;
    ledger_t ledger;
    boolean_t nx_enabled;
    uint32_t tte_index_max;
};

extern addr64_t kvtophys(vm_offset_t addr);
extern vm_offset_t pmap_map(vm_offset_t virt, vm_map_offset_t start, vm_map_offset_t end,
                            vm_prot_t prot, unsigned int flags);
extern vm_offset_t pmap_map_bd(vm_offset_t virt, vm_map_offset_t start, vm_map_offset_t end,
                               vm_prot_t prot, unsigned int flags);
extern void pmap_bootstrap(vm_offset_t vstart);
extern boolean_t pmap_valid_page(ppnum_t pn);
extern unsigned pmap_get_cache_attributes(ppnum_t pn);
extern void invalidate_icache(vm_offset_t addr, unsigned cnt, int phys);
extern void flush_dcache(vm_offset_t addr, unsigned count, int phys);
extern ppnum_t pmap_find_phys(pmap_t map, addr64_t va);
extern void pmap_cpu_init(void);
extern kern_return_t pmap_map_block(pmap_t pmap, addr64_t va, ppnum_t pa, uint32_t size,
                                    vm_prot_t prot, int attr, unsigned int flags);
extern void pmap_disable_NX(pmap_t pmap);
extern void pt_fake_zone_init(int zone_index);
extern void pt_fake_zone_info(int *count, vm_size_t *cur_size, vm_size_t *max_size,
                              vm_size_t *elem_size, vm_size_t *alloc_size, uint64_t *sum_size,
                              int *collectable, int *exhaustable, int *caller_acct);

            #define PMAP_ACTIVATE_MAP(map, thread) ((void)0)
            #define PMAP_DEACTIVATE_MAP(map, thread) ((void)0)
            #define PMAP_SWITCH_CONTEXT(old_th, new_th, my_cpu) ((void)0)
            #define PMAP_SWITCH_USER(th, new_map, my_cpu) \
                do {                                      \
                    (void)(th);                           \
                    (void)(my_cpu);                       \
                    pmap_switch((new_map)->pmap);         \
                } while (0)
            #define PMAP_CONTEXT(pmap, thread) ((void)0)

            #define MARK_CPU_IDLE(my_cpu) ((void)0)
            #define MARK_CPU_ACTIVE(my_cpu) ((void)0)

            #define pmap_kernel_va(VA)                             \
                ((((vm_offset_t)(VA)) >= vm_min_kernel_address) && \
                 (((vm_offset_t)(VA)) <= vm_max_kernel_address))
            #define pmap_resident_count(pmap) ((pmap)->stats.resident_count)
            #define pmap_resident_max(pmap) ((pmap)->stats.resident_max)
            #define pmap_copy(dst_pmap, src_pmap, dst_addr, len, src_addr)
            #define pmap_attribute(pmap, addr, size, attr, value) (KERN_INVALID_ADDRESS)
            #define pmap_attribute_cache_sync(addr, size, attr, value) (KERN_INVALID_ADDRESS)

            #define MACHINE_PMAP_IS_EMPTY 1
extern boolean_t pmap_is_empty(pmap_t pmap, vm_map_offset_t start, vm_map_offset_t end);
            #define MACHINE_BOOTSTRAPPTD 1

kern_return_t pmap_permissions_verify(pmap_t, vm_map_t, vm_offset_t, vm_offset_t);

        #endif /* !ASSEMBLER */
    #endif     /* _ARM_PMAP_H_ */
#endif         /* KERNEL_PRIVATE */
