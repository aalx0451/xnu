#ifdef KERNEL_PRIVATE
    #ifndef _ARM_LOCK_H_
        #define _ARM_LOCK_H_

        #include <sys/appleapiopts.h>

        #ifdef __APPLE_API_PRIVATE
            #ifdef MACH_KERNEL_PRIVATE

                #include <kern/macro_help.h>
                #include <kern/assert.h>
                #include <arm/hw_lock_types.h>
                #include <arm/locks.h>
                #include <mach_rt.h>
                #include <mach_ldebug.h>

typedef lck_rw_t lock_t;

extern unsigned int LockTimeOut;

extern void i_bit_set(int index, void *addr);
extern void i_bit_clear(int index, void *addr);
extern void bit_lock(int index, void *addr);
extern void bit_unlock(int index, void *addr);

static inline long atomic_getl(const volatile long *p)
{
    return *p;
}
static inline short atomic_gets(const volatile short *p)
{
    return *p;
}
static inline char atomic_getb(const volatile char *p)
{
    return *p;
}
static inline void atomic_setl(volatile long *p, long v)
{
    *p = v;
}
static inline void atomic_sets(volatile short *p, short v)
{
    *p = v;
}
static inline void atomic_setb(volatile char *p, char v)
{
    *p = v;
}

static inline void atomic_incl(volatile long *p, long delta)
{
    __atomic_add_fetch(p, delta, __ATOMIC_SEQ_CST);
}

static inline void atomic_decl(volatile long *p, long delta)
{
    __atomic_sub_fetch(p, delta, __ATOMIC_SEQ_CST);
}

static inline int atomic_decl_and_test(volatile long *p, long delta)
{
    return __atomic_sub_fetch(p, delta, __ATOMIC_SEQ_CST) == 0;
}

extern void kernel_preempt_check(void);

            #endif /* MACH_KERNEL_PRIVATE */
        #endif     /* __APPLE_API_PRIVATE */
    #endif         /* _ARM_LOCK_H_ */
#endif             /* KERNEL_PRIVATE */
