#ifndef _ARM_PROC_REG_H_
#define _ARM_PROC_REG_H_

#ifndef ASSEMBLER
    #include <stdint.h>

static inline uint32_t arm_read_sctlr(void)
{
    uint32_t val;
    __asm__ volatile("mrc p15, 0, %0, c1, c0, 0" : "=r"(val));
    return val;
}

static inline void arm_write_sctlr(uint32_t val)
{
    __asm__ volatile("mcr p15, 0, %0, c1, c0, 0" ::"r"(val) : "memory");
}

static inline uint32_t arm_read_cpsr(void)
{
    uint32_t val;
    __asm__ volatile("mrs %0, cpsr" : "=r"(val));
    return val;
}

static inline uintptr_t arm_read_tpidrprw(void)
{
    uintptr_t val;
    __asm__ volatile("mrc p15, 0, %0, c13, c0, 4" : "=r"(val));
    return val;
}

static inline void arm_write_tpidrprw(uintptr_t val)
{
    __asm__ volatile("mcr p15, 0, %0, c13, c0, 4" ::"r"(val) : "memory");
}

static inline uint32_t arm_read_ttbr0(void)
{
    uint32_t val;
    __asm__ volatile("mrc p15, 0, %0, c2, c0, 0" : "=r"(val));
    return val;
}

static inline void arm_write_ttbr0(uint32_t val)
{
    __asm__ volatile("mcr p15, 0, %0, c2, c0, 0" ::"r"(val) : "memory");
}

static inline uint32_t arm_read_ttbr1(void)
{
    uint32_t val;
    __asm__ volatile("mrc p15, 0, %0, c2, c0, 1" : "=r"(val));
    return val;
}

static inline void arm_write_ttbr1(uint32_t val)
{
    __asm__ volatile("mcr p15, 0, %0, c2, c0, 1" ::"r"(val) : "memory");
}

    #define arm_dsb() __asm__ volatile("dsb" ::: "memory")
    #define arm_dmb() __asm__ volatile("dmb" ::: "memory")
    #define arm_isb() __asm__ volatile("isb" ::: "memory")
#endif /* !ASSEMBLER */

/* SCTLR bits */
#define SCTLR_M (1 << 0)
#define SCTLR_A (1 << 1)
#define SCTLR_C (1 << 2)
#define SCTLR_SW (1 << 10)
#define SCTLR_Z (1 << 11)
#define SCTLR_I (1 << 12)
#define SCTLR_V (1 << 13)
#define SCTLR_U (1 << 22)
#define SCTLR_XP (1 << 23)
#define SCTLR_TRE (1 << 28)
#define SCTLR_AFE (1 << 29)

/* PSR bits */
#define PSR_MODE_MASK 0x1f
#define PSR_USER_MODE 0x10
#define PSR_FIQ_MODE 0x11
#define PSR_IRQ_MODE 0x12
#define PSR_SVC_MODE 0x13
#define PSR_ABT_MODE 0x17
#define PSR_UND_MODE 0x1b
#define PSR_SYS_MODE 0x1f
#define PSR_T_BIT (1 << 5)
#define PSR_F_BIT (1 << 6)
#define PSR_I_BIT (1 << 7)
#define PSR_A_BIT (1 << 8)

#ifndef TRAP_DEBUGGER
    #define TRAP_DEBUGGER __asm__ volatile("bkpt #0")
#endif

#endif /* _ARM_PROC_REG_H_ */
