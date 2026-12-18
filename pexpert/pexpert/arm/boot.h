#ifndef _PEXPERT_ARM_BOOT_H
#define _PEXPERT_ARM_BOOT_H

#ifndef ASSEMBLER
    #include <stdint.h>
#endif

#define BOOT_LINE_LENGTH 256
#define BOOT_STRING_LEN BOOT_LINE_LENGTH

#define FB_TEXT_MODE 0x0
#define GRAPHICS_MODE 0x1

#ifndef ASSEMBLER

struct Boot_Video {
    uint32_t v_baseAddr;
    uint32_t v_display;
    uint32_t v_rowBytes;
    uint32_t v_width;
    uint32_t v_height;
    uint32_t v_depth; /* packed: [7:0]=bpp, [15:8]=rotate, [31:16]=scale-1 */
};
typedef struct Boot_Video Boot_Video;

    #define kBootVideoDepthMask 0x000000ffU
    #define kBootVideoRotateShift 8
    #define kBootVideoRotateMask 0x0000ff00U
    #define kBootVideoScaleShift 16

    #define kBootArgsRevision 1
    #define kBootArgsVersion 0x12
    #define kBootArgsVersion1 1
    #define kBootArgsVersion2 2

typedef struct boot_args {
    uint16_t Revision;
    uint16_t Version;
    uint32_t virtBase;
    uint32_t physBase;
    uint32_t memSize;
    uint32_t topOfKernelData;
    Boot_Video Video;
    uint32_t machineType;
    void *deviceTreeP;
    uint32_t deviceTreeLength;
    char CommandLine[BOOT_LINE_LENGTH];
} boot_args;

extern char assert_boot_args_size_is_0x138[sizeof(boot_args) == 0x138 ? 1 : -1];

#endif /* !ASSEMBLER */
#endif /* _PEXPERT_ARM_BOOT_H */
