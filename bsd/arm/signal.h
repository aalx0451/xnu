#ifndef _ARM_SIGNAL_H_
    #define _ARM_SIGNAL_H_ 1

    #include <sys/cdefs.h>

    #ifndef _ANSI_SOURCE
typedef int sig_atomic_t;
        #if !defined(_POSIX_C_SOURCE) || defined(_DARWIN_C_SOURCE)
            #include <sys/appleapiopts.h>
            #ifdef __APPLE_API_OBSOLETE
                #define __need_struct_sigcontext
                #include <arm/_structs.h>
            #endif
        #endif
    #endif

#endif /* _ARM_SIGNAL_H_ */
