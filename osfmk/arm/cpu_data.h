#ifndef _ARM_CPU_DATA_H_
#define _ARM_CPU_DATA_H_

#include <mach_assert.h>
#include <kern/assert.h>
#include <kern/kern_types.h>
#include <kern/queue.h>
#include <kern/processor.h>
#include <kern/pms.h>
#include <pexpert/pexpert.h>
#include <mach/arm/thread_status.h>
#include <mach/arm/vm_param.h>
#include <arm/rtclock_protos.h>
#include <arm/proc_reg.h>

typedef enum { TASK_MAP_32BIT, TASK_MAP_64BIT } task_map_t;

typedef struct rtclock_timer {
    mpqueue_head_t queue;
    uint64_t deadline;
    uint64_t when_set;
    boolean_t has_expired;
} rtclock_timer_t;

struct cpu_data;
typedef struct cpu_data cpu_data_t;

struct cpu_data {
    uint16_t cpu_number;
    uint16_t cpu_flags;
    vm_offset_t intstack_top;
    vm_offset_t cpu_int_stack_top;
    vm_offset_t fiqstack_top;
    vm_offset_t debstack_top;
    thread_t cpu_active_thread;
    thread_t cpu_active_kthread;
    vm_offset_t cpu_active_stack;
    vm_offset_t cpu_kernel_stack;
    void *cpu_int_state;
    int cpu_interrupt_level;
    int cpu_phys_number;
    cpu_id_t cpu_id;
    int cpu_signals;
    int cpu_pending_signals;
    ast_t cpu_pending_ast;
    struct processor *cpu_processor;
    int cpu_preemption_level;
    uint32_t cpu_timebase_low;
    uint32_t cpu_timebase_high;
    vm_offset_t cpu_temp_map[4];
    uint32_t cpu_decrementer;
    uint32_t (*get_decrementer)(void);
    void (*set_decrementer)(uint32_t);
    void *fiq_handler;
    uint64_t (*get_timebase)(void);
    vm_offset_t tbd_hardware_addr;
    uint32_t tbd_hardware_val;
    void *cpu_exc_vectors;
    void *interrupt_handler;
    void *interrupt_nub;
    unsigned int interrupt_source;
    void *interrupt_target;
    void *interrupt_refCon;
    rtclock_timer_t rtclock_timer;
    uint64_t rtcPop;
    pal_rtc_nanotime_t *cpu_nanotime;
    void *cpu_chud;
    void *cpu_console_buf;
    volatile int cpu_running;
    boolean_t cpu_boot_complete;
    uint32_t cpu_active_asid;
    int cpu_type;
    int cpu_subtype;
    int cpu_threadtype;
    struct cpu_data *cpu_this;
};

#define MAX_CPUS 2
extern cpu_data_t BootCpuData;
extern cpu_data_t *CpuDataEntries[MAX_CPUS];

extern cpu_data_t *current_cpu_datap(void);
extern int get_preemption_level(void);
extern int get_interrupt_level(void);
extern int get_cpu_number(void);
extern int get_cpu_phys_number(void);
extern void mp_disable_preemption(void);
extern void mp_enable_preemption(void);
extern void mp_enable_preemption_no_check(void);
extern void enable_preemption_no_check(void);

static inline cpu_data_t *cpu_datap(int cpu)
{
    return CpuDataEntries[cpu];
}

static inline thread_t current_thread_fast(void)
{
    return (thread_t)arm_read_tpidrprw();
}

#define current_thread() current_thread_fast()

#endif /* _ARM_CPU_DATA_H_ */
