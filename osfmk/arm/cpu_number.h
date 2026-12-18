#ifndef _ARM_CPU_NUMBER_H_
#define _ARM_CPU_NUMBER_H_

#ifdef KERNEL_PRIVATE
extern int cpu_number(void);
    #ifdef MACH_KERNEL_PRIVATE
        #include <arm/cpu_data.h>
    #endif
#endif

#endif /* _ARM_CPU_NUMBER_H_ */
