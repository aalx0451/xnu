#ifdef KERNEL_PRIVATE
    #ifndef _ARM_CPU_AFFINITY_H_
        #define _ARM_CPU_AFFINITY_H_
extern int ml_get_max_affinity_sets(void);
extern processor_set_t ml_affinity_to_pset(uint32_t affinity_num);
    #endif
#endif
