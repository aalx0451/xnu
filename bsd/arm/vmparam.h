#ifndef _BSD_ARM_VMPARAM_H_
    #define _BSD_ARM_VMPARAM_H_ 1

    #include <sys/resource.h>

    #define USRSTACK VM_USRSTACK32

    #ifndef DFLDSIZ
        #define DFLDSIZ (RLIM_INFINITY)
    #endif
    #ifndef MAXDSIZ
        #define MAXDSIZ (RLIM_INFINITY)
    #endif
    #ifndef DFLSSIZ
        #define DFLSSIZ (1024 * 1024)
    #endif
    #ifndef MAXSSIZ
        #define MAXSSIZ (8 * 1024 * 1024)
    #endif
    #ifndef DFLCSIZ
        #define DFLCSIZ (0)
    #endif
    #ifndef MAXCSIZ
        #define MAXCSIZ (RLIM_INFINITY)
    #endif

#endif /* _BSD_ARM_VMPARAM_H_ */
