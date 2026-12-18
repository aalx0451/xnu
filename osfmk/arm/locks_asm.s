#include <assym.s>
#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

/* void hw_lock_init(hw_lock_t lock) */
Entry(hw_lock_init)
	mov	r1, #0
	str	r1, [r0]
	dmb	sy
	bx	lr

/* void hw_lock_lock(hw_lock_t lock) */
Entry(hw_lock_lock)
1:
	ldrex	r1, [r0]
	cmp	r1, #0
	bne	2f
	mov	r2, #1
	strex	r3, r2, [r0]
	cmp	r3, #0
	bne	1b
	dmb	sy
	bx	lr
2:
	wfe
	b	1b

/* unsigned int hw_lock_try(hw_lock_t lock) */
Entry(hw_lock_try)
1:
	ldrex	r1, [r0]
	cmp	r1, #0
	bne	2f
	mov	r2, #1
	strex	r3, r2, [r0]
	cmp	r3, #0
	bne	1b
	dmb	sy
	mov	r0, #1
	bx	lr
2:
	clrex
	mov	r0, #0
	bx	lr

/* unsigned int hw_lock_to(hw_lock_t lock, unsigned int timeout) */
Entry(hw_lock_to)
1:
	ldrex	r2, [r0]
	cmp	r2, #0
	bne	2f
	mov	r3, #1
	strex	r12, r3, [r0]
	cmp	r12, #0
	bne	1b
	dmb	sy
	mov	r0, #1
	bx	lr
2:
	subs	r1, r1, #1
	bne	1b
	clrex
	mov	r0, #0
	bx	lr

/* void hw_lock_unlock(hw_lock_t lock) */
Entry(hw_lock_unlock)
	dmb	sy
	mov	r1, #0
	str	r1, [r0]
	dsb	sy
	sev
	bx	lr

/* unsigned int hw_lock_held(hw_lock_t lock) */
Entry(hw_lock_held)
	ldr	r0, [r0]
	cmp	r0, #0
	movne	r0, #1
	bx	lr

/* void i_bit_set(int index, void *addr) */
Entry(i_bit_set)
	mov	r2, #1
	lsl	r2, r2, r0
1:
	ldrex	r3, [r1]
	orr	r3, r3, r2
	strex	r12, r3, [r1]
	cmp	r12, #0
	bne	1b
	dmb	sy
	bx	lr

/* void i_bit_clear(int index, void *addr) */
Entry(i_bit_clear)
	mov	r2, #1
	lsl	r2, r2, r0
1:
	ldrex	r3, [r1]
	bic	r3, r3, r2
	strex	r12, r3, [r1]
	cmp	r12, #0
	bne	1b
	dmb	sy
	bx	lr

/* void bit_lock(int index, void *addr) */
Entry(bit_lock)
	mov	r2, #1
	lsl	r2, r2, r0
1:
	ldrex	r3, [r1]
	tst	r3, r2
	bne	2f
	orr	r3, r3, r2
	strex	r12, r3, [r1]
	cmp	r12, #0
	bne	1b
	dmb	sy
	bx	lr
2:
	wfe
	b	1b

/* void bit_unlock(int index, void *addr) */
Entry(bit_unlock)
	dmb	sy
	mov	r2, #1
	lsl	r2, r2, r0
1:
	ldrex	r3, [r1]
	bic	r3, r3, r2
	strex	r12, r3, [r1]
	cmp	r12, #0
	bne	1b
	dsb	sy
	sev
	bx	lr
