#ifndef _ARM_MISC_PROTOS_H_
#define _ARM_MISC_PROTOS_H_

#include <mach/boolean.h>
#include <mach/kern_return.h>
#include <mach/vm_types.h>
#include <kern/processor.h>
#include <kern/simple_lock.h>

extern void arm_init(void *args);
extern void arm_vm_init(uint64_t msize, void *args);
extern void machine_startup(void *args);
extern void fiq_context_init(boolean_t enable);

extern void cpu_init(void);
extern void cpu_bootstrap(void);
extern processor_t cpu_processor_alloc(boolean_t is_boot_cpu);
extern void cpu_processor_free(processor_t proc);
extern void machine_signal_idle_deferred(processor_t processor);
extern void machine_signal_idle_cancel(processor_t processor);

extern void cache_flush_page_phys(ppnum_t pa);
extern void dcache_incoherent_io_flush64(addr64_t pa, unsigned int count);
extern void dcache_incoherent_io_store64(addr64_t pa, unsigned int count);
extern void bcopy_phys(addr64_t from, addr64_t to, vm_size_t nbytes);
extern void ml_copy_phys(addr64_t from, addr64_t to, vm_size_t nbytes);
extern int apply_func_phys(addr64_t src64, vm_size_t bytes,
                           int (*func)(void *buffer, vm_size_t bytes, void *arg), void *arg);

extern int rtclock_config(void);
extern int rtclock_init(void);
extern void rtc_nanotime_init_commpage(void);
extern void usimple_lock_try_lock_loop(usimple_lock_t l);

extern void console_init(void);
extern void *console_cpu_alloc(boolean_t boot_processor);
extern void console_cpu_free(void *buf);
extern int serial_init(void);
extern void serial_putc(char c);
extern int serial_getc(void);

#endif /* _ARM_MISC_PROTOS_H_ */
