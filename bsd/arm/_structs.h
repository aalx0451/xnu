#include <sys/appleapiopts.h>

#ifdef __need_mcontext_t
    #ifndef __need_struct_mcontext
        #define __need_struct_mcontext
    #endif
#endif

#if defined(__need_struct_mcontext)
    #include <mach/arm/_structs.h>

    #ifndef _STRUCT_MCONTEXT32
        #if __DARWIN_UNIX03
            #define _STRUCT_MCONTEXT32 struct __darwin_mcontext32
_STRUCT_MCONTEXT32
{
    _STRUCT_ARM_EXCEPTION_STATE __es;
    _STRUCT_ARM_THREAD_STATE __ss;
    _STRUCT_ARM_VFP_STATE __fs;
};
        #else
            #define _STRUCT_MCONTEXT32 struct mcontext32
_STRUCT_MCONTEXT32
{
    _STRUCT_ARM_EXCEPTION_STATE es;
    _STRUCT_ARM_THREAD_STATE ss;
    _STRUCT_ARM_VFP_STATE fs;
};
        #endif
    #endif /* _STRUCT_MCONTEXT32 */
    #undef __need_struct_mcontext
#endif /* __need_struct_mcontext */

#ifdef __need_struct_sigcontext
    #undef __need_struct_sigcontext
    #include <mach/arm/_structs.h>
    #ifndef _STRUCT_SIGCONTEXT
        #define _STRUCT_SIGCONTEXT struct sigcontext
_STRUCT_SIGCONTEXT
{
    int sc_onstack;
    int sc_mask;
    _STRUCT_ARM_THREAD_STATE sc_ss;
    _STRUCT_ARM_VFP_STATE sc_fs;
};
    #endif
#endif

#ifdef __need_mcontext_t
    #undef __need_mcontext_t
    #ifndef _MCONTEXT_T
        #define _MCONTEXT_T
typedef _STRUCT_MCONTEXT32 *mcontext_t;
        #define _STRUCT_MCONTEXT _STRUCT_MCONTEXT32
    #endif
#endif

#if !defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE)
    #ifndef ARM_MCONTEXT_SIZE
        #define ARM_MCONTEXT_SIZE sizeof(struct mcontext32)
    #endif
#endif
