#ifndef _ARM_UCONTEXT_H_
#define _ARM_UCONTEXT_H_

#include <sys/appleapiopts.h>
#include <mach/thread_status.h>

#if !__DARWIN_UNIX03
struct mcontext {
    arm_exception_state_t es;
    arm_thread_state_t ss;
    arm_vfp_state_t fs;
};
#else
struct __darwin_mcontext32 {
    _STRUCT_ARM_EXCEPTION_STATE __es;
    _STRUCT_ARM_THREAD_STATE __ss;
    _STRUCT_ARM_VFP_STATE __fs;
};
#endif

#ifndef _MCONTEXT_T
    #define _MCONTEXT_T
typedef __darwin_mcontext32_t mcontext_t;
#endif

#endif /* _ARM_UCONTEXT_H_ */
