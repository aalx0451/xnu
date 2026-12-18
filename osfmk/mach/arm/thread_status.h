#ifndef _MACH_ARM_THREAD_STATUS_H_
#define _MACH_ARM_THREAD_STATUS_H_

#include <mach/arm/_structs.h>
#include <mach/message.h>
#include <mach/arm/thread_state.h>

#define ARM_THREAD_STATE 1
#define ARM_VFP_STATE 2
#define ARM_EXCEPTION_STATE 3
#define ARM_DEBUG_STATE 4
#define THREAD_STATE_NONE 5

#define THREAD_MACHINE_STATE_MAX THREAD_STATE_MAX

#define VALID_THREAD_STATE_FLAVOR(x)                                                  \
    ((x == ARM_THREAD_STATE) || (x == ARM_VFP_STATE) || (x == ARM_EXCEPTION_STATE) || \
     (x == ARM_DEBUG_STATE) || (x == THREAD_STATE_NONE))

typedef _STRUCT_ARM_THREAD_STATE arm_thread_state_t;
#define ARM_THREAD_STATE_COUNT \
    ((mach_msg_type_number_t)(sizeof(arm_thread_state_t) / sizeof(uint32_t)))

typedef _STRUCT_ARM_VFP_STATE arm_vfp_state_t;
#define ARM_VFP_STATE_COUNT ((mach_msg_type_number_t)(sizeof(arm_vfp_state_t) / sizeof(uint32_t)))

typedef _STRUCT_ARM_EXCEPTION_STATE arm_exception_state_t;
#define ARM_EXCEPTION_STATE_COUNT \
    ((mach_msg_type_number_t)(sizeof(arm_exception_state_t) / sizeof(uint32_t)))

typedef _STRUCT_ARM_DEBUG_STATE arm_debug_state_t;
#define ARM_DEBUG_STATE_COUNT \
    ((mach_msg_type_number_t)(sizeof(arm_debug_state_t) / sizeof(uint32_t)))

#define MACHINE_THREAD_STATE ARM_THREAD_STATE
#define MACHINE_THREAD_STATE_COUNT ARM_THREAD_STATE_COUNT

#ifdef XNU_KERNEL_PRIVATE

    #define ARM_SAVED_STATE32 (THREAD_STATE_NONE + 1)

struct arm_saved_state {
    uint32_t r[13];
    uint32_t sp;
    uint32_t lr;
    uint32_t pc;
    uint32_t cpsr;
    uint32_t fsr;
    uint32_t far;
    uint32_t exception;
};
typedef struct arm_saved_state arm_saved_state_t;

struct arm_vfp_saved_state {
    uint32_t r[64];
    uint32_t fpscr;
    uint32_t fpexc;
};
typedef struct arm_vfp_saved_state arm_vfp_saved_state_t;

typedef struct arm_debug_state arm_debug_state_internal_t;

static inline boolean_t is_saved_state32(const arm_saved_state_t *iss __attribute__((unused)))
{
    return TRUE;
}

static inline arm_saved_state_t *saved_state32(arm_saved_state_t *iss)
{
    return iss;
}

#endif /* XNU_KERNEL_PRIVATE */

#endif /* _MACH_ARM_THREAD_STATUS_H_ */
