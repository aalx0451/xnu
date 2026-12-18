#ifndef _ARM_TRAP_H_
#define _ARM_TRAP_H_

#define T_RESET 0
#define T_UNDEF 1
#define T_SWI 2
#define T_PREFETCH_ABT 3
#define T_DATA_ABT 4
#define T_RESERVED 5
#define T_IRQ 6
#define T_FIQ 7
#define TRAP_DEBUGGER __asm__ volatile("bkpt #0")

#if !defined(ASSEMBLER) && defined(MACH_KERNEL)
    #include <arm/thread.h>
typedef kern_return_t (*perfCallback)(int trapno, void *regs, uintptr_t *lo_spp, int);
typedef kern_return_t (*perfASTCallback)(ast_t reasons, ast_t *myast);
extern volatile perfCallback perfTrapHook;
extern volatile perfASTCallback perfASTHook;
extern volatile perfCallback perfIntHook;
extern void sleh_undef(arm_saved_state_t *state);
extern void sleh_abort(arm_saved_state_t *state, int type);
extern void sleh_irq(arm_saved_state_t *state);
extern void sleh_swi(arm_saved_state_t *state);
#endif

#endif /* _ARM_TRAP_H_ */
