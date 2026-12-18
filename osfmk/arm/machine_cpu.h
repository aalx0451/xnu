#ifndef _ARM_MACHINE_CPU_H_
#define _ARM_MACHINE_CPU_H_

#include <mach/mach_types.h>
#include <mach/boolean.h>
#include <kern/kern_types.h>
#include <pexpert/pexpert.h>
#include <sys/cdefs.h>

__BEGIN_DECLS
void cpu_machine_init(void);
kern_return_t cpu_register(int *slot_nump);
int cpu_signal_handler(arm_saved_state_t *regs);
__END_DECLS

static inline void cpu_halt(void)
{
    __asm__ volatile("cpsid if; 1: wfi; b 1b");
}

static inline void cpu_pause(void)
{
    __asm__ volatile("yield");
}

#endif /* _ARM_MACHINE_CPU_H_ */
