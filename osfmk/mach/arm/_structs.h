#ifndef _MACH_ARM__STRUCTS_H_
#define _MACH_ARM__STRUCTS_H_

#include <arm/_types.h>

#if __DARWIN_UNIX03
    #define _STRUCT_ARM_THREAD_STATE struct __darwin_arm_thread_state
_STRUCT_ARM_THREAD_STATE
{
    __uint32_t __r[13];
    __uint32_t __sp;
    __uint32_t __lr;
    __uint32_t __pc;
    __uint32_t __cpsr;
};

    #define _STRUCT_ARM_VFP_STATE struct __darwin_arm_vfp_state
_STRUCT_ARM_VFP_STATE
{
    __uint32_t __r[64];
    __uint32_t __fpscr;
};

    #define _STRUCT_ARM_EXCEPTION_STATE struct __darwin_arm_exception_state
_STRUCT_ARM_EXCEPTION_STATE
{
    __uint32_t __exception;
    __uint32_t __fsr;
    __uint32_t __far;
};

    #define _STRUCT_ARM_DEBUG_STATE struct __darwin_arm_debug_state
_STRUCT_ARM_DEBUG_STATE
{
    __uint32_t __bvr[16];
    __uint32_t __bcr[16];
    __uint32_t __wvr[16];
    __uint32_t __wcr[16];
};
#else /* !__DARWIN_UNIX03 */
    #define _STRUCT_ARM_THREAD_STATE struct arm_thread_state
_STRUCT_ARM_THREAD_STATE
{
    __uint32_t r[13];
    __uint32_t sp;
    __uint32_t lr;
    __uint32_t pc;
    __uint32_t cpsr;
};

    #define _STRUCT_ARM_VFP_STATE struct arm_vfp_state
_STRUCT_ARM_VFP_STATE
{
    __uint32_t r[64];
    __uint32_t fpscr;
};

    #define _STRUCT_ARM_EXCEPTION_STATE struct arm_exception_state
_STRUCT_ARM_EXCEPTION_STATE
{
    __uint32_t exception;
    __uint32_t fsr;
    __uint32_t far;
};

    #define _STRUCT_ARM_DEBUG_STATE struct arm_debug_state
_STRUCT_ARM_DEBUG_STATE
{
    __uint32_t bvr[16];
    __uint32_t bcr[16];
    __uint32_t wvr[16];
    __uint32_t wcr[16];
};
#endif /* __DARWIN_UNIX03 */

#endif /* _MACH_ARM__STRUCTS_H_ */
