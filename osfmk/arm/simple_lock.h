#ifdef KERNEL_PRIVATE
    #ifndef _ARM_SIMPLE_LOCK_TYPES_H_
        #define _ARM_SIMPLE_LOCK_TYPES_H_

        #include <mach/boolean.h>
        #include <kern/kern_types.h>
        #include <sys/appleapiopts.h>

        #if defined(MACH_KERNEL_PRIVATE) && defined(__APPLE_API_PRIVATE)
            #include <arm/hw_lock_types.h>
            #include <mach_ldebug.h>

            #if MACH_LDEBUG
                #define USLOCK_DEBUG 1
            #else
                #define USLOCK_DEBUG 0
            #endif

typedef struct uslock_debug {
    void *lock_pc;
    void *lock_thread;
    void *unlock_thread;
    void *unlock_pc;
    unsigned long duration[2];
    unsigned short state;
    unsigned char lock_cpu;
    unsigned char unlock_cpu;
} uslock_debug;

typedef struct slock {
    hw_lock_data_t interlock;
            #if USLOCK_DEBUG
    unsigned short lock_type;
                #define USLOCK_TAG 0x5353
    uslock_debug debug;
            #endif
} usimple_lock_data_t, *usimple_lock_t;

        #else
typedef struct slock {
    unsigned long lock_data[10];
} usimple_lock_data_t, *usimple_lock_t;
        #endif

        #define USIMPLE_LOCK_NULL ((usimple_lock_t)0)

        #if !defined(decl_simple_lock_data)
typedef usimple_lock_data_t *simple_lock_t;
typedef usimple_lock_data_t simple_lock_data_t;
            #define decl_simple_lock_data(class, name) class simple_lock_data_t name;
        #endif

    #endif /* !_ARM_SIMPLE_LOCK_TYPES_H_ */
#endif     /* KERNEL_PRIVATE */
