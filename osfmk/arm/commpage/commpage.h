#ifndef _ARM_COMMPAGE_H
#define _ARM_COMMPAGE_H

#ifndef __ASSEMBLER__
    #include <stdint.h>
extern void commpage_disable_timestamp(void);
extern void commpage_set_timestamp(uint64_t tbr, uint64_t secs, uint64_t frac, uint64_t scale,
                                   uint64_t tick_per_sec);
extern void commpage_update_active_cpus(void);
extern void commpage_update_timebase(void);
extern void commpage_set_spin_count(unsigned int count);
extern void commpage_set_memory_pressure(unsigned int pressure);
extern void commpage_sched_gen_inc(void);
#endif

#endif /* _ARM_COMMPAGE_H */
