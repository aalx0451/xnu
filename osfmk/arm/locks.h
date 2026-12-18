#ifndef _ARM_LOCKS_H_
#define _ARM_LOCKS_H_

#include <sys/appleapiopts.h>
#include <kern/kern_types.h>

#ifdef MACH_KERNEL_PRIVATE
    #include <arm/hw_lock_types.h>

extern unsigned int LcksOpts;
    #define enaLkDeb 0x00000001
    #define enaLkStat 0x00000002
#endif

#if defined(MACH_KERNEL_PRIVATE)
typedef struct {
    volatile uintptr_t interlock;
    #if MACH_LDEBUG
    unsigned long lck_spin_pad[9];
    #endif
} lck_spin_t;

    #define LCK_SPIN_TAG_DESTROYED 0x00002007
#else
    #ifdef KERNEL_PRIVATE
typedef struct {
    unsigned long opaque[10];
} lck_spin_t;
    #else
typedef struct __lck_spin_t__ lck_spin_t;
    #endif
#endif

#ifdef MACH_KERNEL_PRIVATE
typedef struct _lck_mtx_ {
    union {
        struct {
            volatile uintptr_t lck_mtxd_owner;
            union {
                struct {
                    volatile uint32_t lck_mtxd_waiters : 16, lck_mtxd_pri : 8, lck_mtxd_ilocked : 1,
                        lck_mtxd_mlocked : 1, lck_mtxd_promoted : 1, lck_mtxd_spin : 1,
                        lck_mtxd_is_ext : 1, lck_mtxd_pad3 : 3;
                };
                uint32_t lck_mtxd_state;
            };
        } lck_mtxd;
        struct {
            struct _lck_mtx_ext_ *lck_mtxi_ptr;
            uint32_t lck_mtxi_tag;
        } lck_mtxi;
    } lck_mtx_sw;
} lck_mtx_t;

    #define lck_mtx_owner lck_mtx_sw.lck_mtxd.lck_mtxd_owner
    #define lck_mtx_waiters lck_mtx_sw.lck_mtxd.lck_mtxd_waiters
    #define lck_mtx_pri lck_mtx_sw.lck_mtxd.lck_mtxd_pri
    #define lck_mtx_promoted lck_mtx_sw.lck_mtxd.lck_mtxd_promoted
    #define lck_mtx_is_ext lck_mtx_sw.lck_mtxd.lck_mtxd_is_ext
    #define lck_mtx_tag lck_mtx_sw.lck_mtxi.lck_mtxi_tag
    #define lck_mtx_ptr lck_mtx_sw.lck_mtxi.lck_mtxi_ptr
    #define lck_mtx_state lck_mtx_sw.lck_mtxd.lck_mtxd_state

    #define LCK_MTX_TAG_INDIRECT 0x07ff1007
    #define LCK_MTX_TAG_DESTROYED 0x07fe2007

extern unsigned int MutexSpin;
extern void lck_mtx_lock_mark_destroyed(lck_mtx_t *mutex);
extern int lck_mtx_lock_grab_mutex(lck_mtx_t *mutex);

typedef struct {
    unsigned int type;
    vm_offset_t pc;
    vm_offset_t thread;
} lck_mtx_deb_t;

    #define MUTEX_TAG 0x4d4d

typedef struct {
    unsigned int lck_mtx_stat_data;
} lck_mtx_stat_t;

typedef struct _lck_mtx_ext_ {
    lck_mtx_t lck_mtx;
    struct _lck_grp_ *lck_mtx_grp;
    unsigned int lck_mtx_attr;
    lck_mtx_deb_t lck_mtx_deb;
    uint64_t lck_mtx_stat;
} lck_mtx_ext_t;

    #define LCK_MTX_ATTR_DEBUG 0x1
    #define LCK_MTX_ATTR_DEBUGb 0
    #define LCK_MTX_ATTR_STAT 0x2
    #define LCK_MTX_ATTR_STATb 1

#else /* MACH_KERNEL_PRIVATE */
    #if defined(XNU_KERNEL_PRIVATE) || defined(KERNEL_PRIVATE)
typedef struct {
    unsigned long opaque[2];
} lck_mtx_t;
typedef struct {
    unsigned long opaque[10];
} lck_mtx_ext_t;
    #else
typedef struct __lck_mtx_t__ lck_mtx_t;
typedef struct __lck_mtx_ext_t__ lck_mtx_ext_t;
    #endif
#endif

#ifdef MACH_KERNEL_PRIVATE
    #pragma pack(1)
typedef struct _lck_rw_t_internal_ {
    volatile uint16_t lck_rw_shared_count;
    volatile uint8_t lck_rw_interlock;
    volatile uint8_t lck_rw_priv_excl : 1, lck_rw_want_upgrade : 1, lck_rw_want_write : 1,
        lck_r_waiting : 1, lck_w_waiting : 1, lck_rw_can_sleep : 1, lck_rw_padb6 : 2;
    uint32_t lck_rw_tag;
    uint32_t lck_rw_pad8;
} lck_rw_t;
    #pragma pack()

    #define LCK_RW_ATTR_DEBUG 0x1
    #define LCK_RW_ATTR_DEBUGb 0
    #define LCK_RW_ATTR_STAT 0x2
    #define LCK_RW_ATTR_STATb 1
    #define LCK_RW_ATTR_READ_PRI 0x3
    #define LCK_RW_ATTR_READ_PRIb 2
    #define LCK_RW_ATTR_DIS_THREAD 0x40000000
    #define LCK_RW_ATTR_DIS_THREADb 30
    #define LCK_RW_ATTR_DIS_MYLOCK 0x10000000
    #define LCK_RW_ATTR_DIS_MYLOCKb 28
    #define LCK_RW_TAG_DESTROYED 0x00002007

#else
    #ifdef KERNEL_PRIVATE
        #pragma pack(1)
typedef struct {
    uint32_t opaque[3];
} lck_rw_t;
        #pragma pack()
    #else
typedef struct __lck_rw_t__ lck_rw_t;
    #endif
#endif

#endif /* _ARM_LOCKS_H_ */
