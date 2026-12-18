#ifndef _ARM_THREAD_H_
#define _ARM_THREAD_H_

#include <mach/boolean.h>
#include <mach/arm/vm_types.h>
#include <mach/thread_status.h>
#include <kern/lock.h>
#include <arm/cpu_data.h>

struct arm_kernel_state {
    uint32_t k_r4;
    uint32_t k_r5;
    uint32_t k_r6;
    uint32_t k_r7;
    uint32_t k_r8;
    uint32_t k_r9;
    uint32_t k_r10;
    uint32_t k_r11;
    uint32_t k_sp;
    uint32_t k_lr;
    uint32_t k_pc;
    uint32_t k_cpsr;
};

struct machine_thread {
    arm_saved_state_t user_regs;
    arm_vfp_saved_state_t vfp_regs;
    uint32_t vfp_valid;
    uint32_t ttbcr;
    uint32_t user_ttb;
    uint32_t kernel_ttb;
    uint32_t asid;
    vm_offset_t kstackptr;
    cpu_data_t *CpuDatap;
    int preemption_count;
    arm_saved_state_t *PcbData;
    uint64_t cthread_self;
    uint32_t specFlags;
#define OnProc 0x1
#define CopyIOActive 0x2
};
typedef struct machine_thread *pcb_t;

#define THREAD_TO_PCB(Thr) (&(Thr)->machine)
#define USER_STATE(Thr) (&(Thr)->machine.user_regs)
#define USER_REGS32(Thr) (&(Thr)->machine.user_regs)
#define user_pc(Thr) ((Thr)->machine.user_regs.pc)

#define STACK_IKS(stack) ((struct arm_kernel_state *)((stack) + kernel_stack_size) - 1)
#define GET_RETURN_PC(addr) (__builtin_return_address(0))

extern unsigned int _MachineStateCount[];
extern void *get_user_regs(thread_t);
extern void *act_thread_csave(void);
extern void act_thread_catt(void *ctx);
extern void act_thread_cfree(void *ctx);

#endif /* _ARM_THREAD_H_ */
