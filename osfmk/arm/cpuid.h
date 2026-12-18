#ifndef _ARM_CPUID_H_
#define _ARM_CPUID_H_

#include <stdint.h>
#include <mach/mach_types.h>
#include <mach/machine.h>

typedef enum { Lnone, L1I, L1D, L2U, L3U, LCACHE_MAX } cache_type_t;

typedef struct {
    uint32_t cpu_type;
    uint32_t cpu_subtype;
    uint32_t cpufamily;
    uint32_t cache_size[LCACHE_MAX];
    uint32_t cache_linesize;
    uint32_t core_count;
    uint32_t thread_count;
    uint32_t arm_arch;
    uint32_t arm_implementor;
    uint32_t arm_part;
    uint32_t arm_variant;
    uint32_t arm_revision;
} arm_cpu_info_t;

extern void cpuid_set_info(void);
extern arm_cpu_info_t *cpuid_info(void);
extern cpu_type_t cpuid_cputype(void);
extern cpu_subtype_t cpuid_cpusubtype(void);
extern uint32_t cpuid_cpufamily(void);

#endif /* _ARM_CPUID_H_ */
