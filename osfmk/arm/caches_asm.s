#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

Entry(invalidate_icache_all)
	mov	r0, #0
	mcr	p15, 0, r0, c7, c5, 0	/* ICIALLU */
	mcr	p15, 0, r0, c7, c5, 6	/* BPIALL */
	dsb	sy
	isb	sy
	bx	lr

/* void invalidate_icache_va(vm_offset_t addr, unsigned cnt) */
Entry(invalidate_icache_va)
	add	r1, r0, r1
	bic	r0, r0, #31
1:
	cmp	r0, r1
	bhs	2f
	mcr	p15, 0, r0, c7, c5, 1	/* ICIMVAU */
	add	r0, r0, #32
	b	1b
2:
	mov	r0, #0
	mcr	p15, 0, r0, c7, c5, 6	/* BPIALL */
	dsb	sy
	isb	sy
	bx	lr

/* void flush_dcache_va(vm_offset_t addr, unsigned cnt) */
Entry(flush_dcache_va)
	add	r1, r0, r1
	bic	r0, r0, #31
1:
	cmp	r0, r1
	bhs	2f
	mcr	p15, 0, r0, c7, c14, 1	/* DCCIMVAC */
	add	r0, r0, #32
	b	1b
2:
	dsb	sy
	bx	lr

/* void clean_dcache_va(vm_offset_t addr, unsigned cnt) */
Entry(clean_dcache_va)
	add	r1, r0, r1
	bic	r0, r0, #31
1:
	cmp	r0, r1
	bhs	2f
	mcr	p15, 0, r0, c7, c10, 1	/* DCCMVAC */
	add	r0, r0, #32
	b	1b
2:
	dsb	sy
	bx	lr

Entry(flush_tlb)
	mov	r0, #0
	mcr	p15, 0, r0, c8, c7, 0	/* TLBIALL */
	dsb	sy
	isb	sy
	bx	lr

Entry(flush_mmu_tlb_mva)
	mcr	p15, 0, r0, c8, c7, 1	/* TLBIMVA */
	dsb	sy
	isb	sy
	bx	lr

Entry(flush_mmu_tlb_asid)
	mcr	p15, 0, r0, c8, c7, 2	/* TLBIASID */
	dsb	sy
	isb	sy
	bx	lr
