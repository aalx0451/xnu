#if KERNEL_PRIVATE
    #ifndef _BSD_ARM_PSL_H_
        #define _BSD_ARM_PSL_H_

        #define PSR_USER_MODE 0x10
        #define PSR_SVC_MODE 0x13
        #define PSR_MODE_MASK 0x1f
        #define PSR_T_BIT 0x20
        #define PSR_F_BIT 0x40
        #define PSR_I_BIT 0x80
        #define PSR_A_BIT 0x100
        #define PSR_USER_MASK 0xf80f0020U

    #endif /* _BSD_ARM_PSL_H_ */
#endif     /* KERNEL_PRIVATE */
