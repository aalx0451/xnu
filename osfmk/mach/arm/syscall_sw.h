#ifdef PRIVATE
    #ifndef _MACH_ARM_SYSCALL_SW_H_
        #define _MACH_ARM_SYSCALL_SW_H_

        #define UNIX_INT 0x80
        #define MACH_INT 0x80
        #define MACHDEP_INT 0x80
        #define DIAG_INT 0x80

        #define SYSCALL_CLASS_SHIFT 24
        #define SYSCALL_CLASS_MASK (0xFF << SYSCALL_CLASS_SHIFT)
        #define SYSCALL_NUMBER_MASK (~SYSCALL_CLASS_MASK)

        #define SYSCALL_CLASS_NONE 0
        #define SYSCALL_CLASS_MACH 1
        #define SYSCALL_CLASS_UNIX 2
        #define SYSCALL_CLASS_MDEP 3
        #define SYSCALL_CLASS_DIAG 4
        #define SYSCALL_CLASS_IPC 5

        #define SYSCALL_CONSTRUCT_MACH(n) \
            ((SYSCALL_CLASS_MACH << SYSCALL_CLASS_SHIFT) | (SYSCALL_NUMBER_MASK & (n)))
        #define SYSCALL_CONSTRUCT_UNIX(n) \
            ((SYSCALL_CLASS_UNIX << SYSCALL_CLASS_SHIFT) | (SYSCALL_NUMBER_MASK & (n)))
        #define SYSCALL_CONSTRUCT_MDEP(n) \
            ((SYSCALL_CLASS_MDEP << SYSCALL_CLASS_SHIFT) | (SYSCALL_NUMBER_MASK & (n)))
        #define SYSCALL_CONSTRUCT_DIAG(n) \
            ((SYSCALL_CLASS_DIAG << SYSCALL_CLASS_SHIFT) | (SYSCALL_NUMBER_MASK & (n)))

    #endif /* _MACH_ARM_SYSCALL_SW_H_ */
#endif     /* PRIVATE */
