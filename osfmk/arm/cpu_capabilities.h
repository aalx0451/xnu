#ifdef PRIVATE
    #ifndef _ARM_CPU_CAPABILITIES_H
        #define _ARM_CPU_CAPABILITIES_H

        #ifndef __ASSEMBLER__
            #include <stdint.h>
            #include <sys/cdefs.h>
        #endif

        #define kHasVFP 0x00000001
        #define kHasNEON 0x00000002
        #define kHasNEON_HPFP 0x00000004
        #define kCache32 0x00000010
        #define kCache64 0x00000020
        #define kCache128 0x00000040
        #define kFastThreadLocalStorage 0x00000080
        #define kUP 0x00008000
        #define kNumCPUs 0x00FF0000
        #define kNumCPUsShift 16
        #define kHasEvent 0x01000000

        #ifndef __ASSEMBLER__
__BEGIN_DECLS
extern uint32_t _get_cpu_capabilities(void);
__END_DECLS

static inline int _NumCPUs(void)
{
    return (int)(_get_cpu_capabilities() & kNumCPUs) >> kNumCPUsShift;
}
        #endif

        #define _COMM_PAGE32_AREA_LENGTH (1 * 4096)
        #define _COMM_PAGE32_BASE_ADDRESS (0xFFFF4000U)
        #define _COMM_PAGE32_START_ADDRESS (_COMM_PAGE32_BASE_ADDRESS)
        #define _COMM_PAGE32_AREA_USED (1 * 4096)
        #define _COMM_PAGE32_SIGS_OFFSET 0x8000
        #define _COMM_PAGE32_OBJC_SIZE 0ULL
        #define _COMM_PAGE32_OBJC_BASE 0ULL

        #define _COMM_PAGE_AREA_LENGTH _COMM_PAGE32_AREA_LENGTH
        #define _COMM_PAGE_BASE_ADDRESS _COMM_PAGE32_BASE_ADDRESS
        #define _COMM_PAGE_START_ADDRESS _COMM_PAGE32_START_ADDRESS
        #define _COMM_PAGE_AREA_USED _COMM_PAGE32_AREA_USED
        #define _COMM_PAGE_SIGS_OFFSET _COMM_PAGE32_SIGS_OFFSET

        #define _COMM_PAGE_SIGNATURE (_COMM_PAGE_START_ADDRESS + 0x000)
        #define _COMM_PAGE_SIGNATURELEN 0x10
        #define _COMM_PAGE_VERSION (_COMM_PAGE_START_ADDRESS + 0x01E)
        #define _COMM_PAGE_THIS_VERSION 3
        #define _COMM_PAGE_CPU_CAPABILITIES (_COMM_PAGE_START_ADDRESS + 0x020)
        #define _COMM_PAGE_NCPUS (_COMM_PAGE_START_ADDRESS + 0x022)
        #define _COMM_PAGE_CACHE_LINESIZE (_COMM_PAGE_START_ADDRESS + 0x026)
        #define _COMM_PAGE_SCHED_GEN (_COMM_PAGE_START_ADDRESS + 0x028)
        #define _COMM_PAGE_MEMORY_PRESSURE (_COMM_PAGE_START_ADDRESS + 0x02C)
        #define _COMM_PAGE_SPIN_COUNT (_COMM_PAGE_START_ADDRESS + 0x030)
        #define _COMM_PAGE_ACTIVE_CPUS (_COMM_PAGE_START_ADDRESS + 0x034)
        #define _COMM_PAGE_PHYSICAL_CPUS (_COMM_PAGE_START_ADDRESS + 0x035)
        #define _COMM_PAGE_LOGICAL_CPUS (_COMM_PAGE_START_ADDRESS + 0x036)
        #define _COMM_PAGE_MEMORY_SIZE (_COMM_PAGE_START_ADDRESS + 0x038)
        #define _COMM_PAGE_CPUFAMILY (_COMM_PAGE_START_ADDRESS + 0x040)
        #define _COMM_PAGE_TIME_DATA_START (_COMM_PAGE_START_ADDRESS + 0x050)
        #define _COMM_PAGE_END (_COMM_PAGE_START_ADDRESS + 0xFFF)

        #define _COMM_PAGE32_TEXT_START (_COMM_PAGE32_BASE_ADDRESS + 0x1000)
        #define _COMM_PAGE_TEXT_START _COMM_PAGE32_TEXT_START
        #define _COMM_PAGE_TEXT_AREA_USED (1 * 4096)
        #define _COMM_PAGE_TEXT_AREA_LENGTH (1 * 4096)
        #define _PFZ32_SLIDE_RANGE 1
        #define _COMM_PAGE64_BASE_ADDRESS 0ULL
        #define _COMM_PAGE64_AREA_LENGTH 0ULL
        #define _COMM_PAGE64_OBJC_SIZE 0ULL
        #define _COMM_PAGE64_OBJC_BASE 0ULL
        #define _COMM_PAGE64_TEXT_START 0ULL

    #endif /* _ARM_CPU_CAPABILITIES_H */
#endif     /* PRIVATE */
