#ifdef KERNEL_PRIVATE
    #ifndef _ARM_IO_MAP_ENTRIES_H
        #define _ARM_IO_MAP_ENTRIES_H
        #include <sys/cdefs.h>
        #include <sys/appleapiopts.h>
__BEGIN_DECLS
extern vm_offset_t io_map(vm_map_offset_t phys_addr, vm_size_t size, unsigned int flags);
extern vm_offset_t io_map_spec(vm_map_offset_t phys_addr, vm_size_t size, unsigned int flags);
__END_DECLS
    #endif
#endif
