#ifndef _FASTTRAP_ISA_H
#define _FASTTRAP_ISA_H

#include <sys/types.h>
#include <stdint.h>

#define FASTTRAP_MAX_INSTR_SIZE 4
#define FASTTRAP_INSTR 0xe7ffdefeU
#define FASTTRAP_SUNWDTRACE_SIZE 64

typedef uint32_t fasttrap_instr_t;

typedef struct fasttrap_machtp {
    uint32_t ftmt_instr;
    uint8_t ftmt_size;
    uint8_t ftmt_type;
    user_addr_t ftmt_dest;
} fasttrap_machtp_t;

#define FASTTRAP_RETURN_AFRAMES 6
#define FASTTRAP_ENTRY_AFRAMES 5
#define FASTTRAP_OFFSET_AFRAMES 5

#endif /* _FASTTRAP_ISA_H */
