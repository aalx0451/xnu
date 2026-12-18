#ifndef _BSD_ARM_PROFILE_H_
#define _BSD_ARM_PROFILE_H_

#include <sys/appleapiopts.h>

#ifdef KERNEL
    #ifdef __APPLE_API_UNSTABLE
        #define MCOUNT_INIT
        #define MCOUNT_ENTER
        #define MCOUNT_EXIT
    #endif
#endif

#endif /* _BSD_ARM_PROFILE_H_ */
