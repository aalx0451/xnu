#ifndef _MACH_ARM_VM_PARAM_H_
#define _MACH_ARM_VM_PARAM_H_

#define BYTE_SIZE 8

#define ARM_PGBYTES 4096
#define ARM_PGSHIFT 12

#define PAGE_SIZE ARM_PGBYTES
#define PAGE_SHIFT ARM_PGSHIFT
#define PAGE_MASK (PAGE_SIZE - 1)

#define ARM_LPGBYTES (1024 * 1024)
#define ARM_LPGSHIFT 20
#define ARM_LPGMASK (ARM_LPGBYTES - 1)

#define arm_btop(x) ((ppnum_t)((x) >> ARM_PGSHIFT))
#define machine_btop(x) arm_btop(x)
#define arm_ptob(x) (((pmap_paddr_t)(x)) << ARM_PGSHIFT)
#define machine_ptob(x) arm_ptob(x)

#define arm_round_page(x) ((((pmap_paddr_t)(x)) + ARM_PGBYTES - 1) & ~(ARM_PGBYTES - 1))
#define arm_trunc_page(x) (((pmap_paddr_t)(x)) & ~(ARM_PGBYTES - 1))

#define VM_MIN_ADDRESS ((vm_offset_t)0x00000000)
#define VM_MAX_ADDRESS ((vm_offset_t)0x40000000)
#define VM_USRSTACK32 ((vm_offset_t)0x2FE00000)
#define VM_MAX_PAGE_ADDRESS ((user_addr_t)0x3FE00000ULL)
#define VM_MAX_USER_PAGE_ADDRESS ((user_addr_t)0x3FFFF000ULL)

#define MACH_VM_MIN_ADDRESS ((mach_vm_offset_t)0)
#define MACH_VM_MAX_ADDRESS ((mach_vm_offset_t)VM_MAX_PAGE_ADDRESS)

#ifdef KERNEL_PRIVATE

    #define KB (1024ULL)
    #define MB (1024 * KB)
    #define GB (1024 * MB)

    #define KERNEL_MAXMEM (2ULL * GB)

    #define KERNEL_IMAGE_TO_PHYS(x) (x)
    #define VM_MIN_KERNEL_ADDRESS ((vm_offset_t)0x80000000)
    #define VM_MIN_KERNEL_AND_KEXT_ADDRESS VM_MIN_KERNEL_ADDRESS
    #define VM_MAX_KERNEL_ADDRESS ((vm_offset_t)0xFFEFFFFF)

    #define KERNEL_STACK_SIZE (ARM_PGBYTES * 4)
    #define INTSTACK_SIZE (ARM_PGBYTES * 4)
    #define FIQSTACK_SIZE (ARM_PGBYTES * 1)
    #define DEBSTACK_SIZE (ARM_PGBYTES * 1)

    #define VM_MAP_MIN_ADDRESS MACH_VM_MIN_ADDRESS
    #define VM_MAP_MAX_ADDRESS MACH_VM_MAX_ADDRESS

    #ifdef MACH_KERNEL_PRIVATE

        #define VM32_SUPPORT 1
        #define VM32_MIN_ADDRESS ((vm32_offset_t)0)
        #define VM32_MAX_ADDRESS ((vm32_offset_t)(VM_MAX_PAGE_ADDRESS & 0xFFFFFFFF))

        #define KALLOC_MINSIZE 16
        #define KALLOC_LOG2_MINALIGN 4

        #define LINEAR_KERNEL_ADDRESS ((vm_offset_t)0x80000000)
        #define VM_MIN_KERNEL_LOADED_ADDRESS ((vm_offset_t)0x80000000)
        #define VM_MAX_KERNEL_LOADED_ADDRESS ((vm_offset_t)0x9FFFFFFF)

        #define NCOPY_WINDOWS 0

        #define trunc_arm_to_vm(p) (atop(trunc_page(arm_ptob(p))))
        #define round_arm_to_vm(p) (atop(round_page(arm_ptob(p))))
        #define vm_to_arm(p) (arm_btop(ptoa(p)))

        #define PMAP_SET_CACHE_ATTR(mem, object, cache_attr, batch_pmap_op) \
            MACRO_BEGIN                                                     \
            pmap_set_cache_attributes((mem)->phys_page, (cache_attr));      \
            (object)->set_cache_attr = TRUE;                                \
            (void)batch_pmap_op;                                            \
            MACRO_END

        #define PMAP_BATCH_SET_CACHE_ATTR(object, user_page_list, cache_attr, num_pages, \
                                          batch_pmap_op)                                 \
            MACRO_BEGIN(void) user_page_list;                                            \
            (void)num_pages;                                                             \
            (void)batch_pmap_op;                                                         \
            MACRO_END

        #define IS_USERADDR64_CANONICAL(addr) ((addr) < (VM_MAX_USER_PAGE_ADDRESS + PAGE_SIZE))

    #endif /* MACH_KERNEL_PRIVATE */
#endif     /* KERNEL_PRIVATE */

#endif /* _MACH_ARM_VM_PARAM_H_ */
