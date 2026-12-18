#ifndef _BSD_ARM_REBOOT_H_
#define _BSD_ARM_REBOOT_H_

#include <sys/appleapiopts.h>

#ifdef BSD_KERNEL_PRIVATE
    #define RB_POWERDOWN 0x00010000
    #define RB_NOBOOTRC 0x00020000
    #define RB_DEBUG 0x00040000
    #define RB_EJECT 0x00080000
    #define RB_COMMAND 0x00100000
#endif

#endif /* _BSD_ARM_REBOOT_H_ */
