#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

/* Boolean OSCompareAndSwap(UInt32 oldValue, UInt32 newValue, volatile UInt32 *address) */
ENTRY2(OSCompareAndSwap, OSCompareAndSwapPtr)
1:
	ldrex	r3, [r2]
	cmp	r3, r0
	bne	2f
	strex	r12, r1, [r2]
	cmp	r12, #0
	bne	1b
	dmb	sy
	mov	r0, #1
	bx	lr
2:
	clrex
	mov	r0, #0
	bx	lr

/* Boolean OSCompareAndSwap64(UInt64 oldValue, UInt64 newValue, volatile UInt64 *address) */
Entry(OSCompareAndSwap64)
	push	{r4, r5, r6, r7}
	ldr	r12, [sp, #16]
1:
	ldrexd	r4, r5, [r12]
	cmp	r4, r0
	cmpeq	r5, r1
	bne	2f
	strexd	r6, r2, r3, [r12]
	cmp	r6, #0
	bne	1b
	dmb	sy
	mov	r0, #1
	pop	{r4, r5, r6, r7}
	bx	lr
2:
	clrex
	mov	r0, #0
	pop	{r4, r5, r6, r7}
	bx	lr

/* SInt32 OSAddAtomic(SInt32 amount, volatile SInt32 *address) -> returns old value */
ENTRY2(OSAddAtomic, OSAddAtomicLong)
1:
	ldrex	r2, [r1]
	add	r3, r2, r0
	strex	r12, r3, [r1]
	cmp	r12, #0
	bne	1b
	dmb	sy
	mov	r0, r2
	bx	lr

/* SInt64 OSAddAtomic64(SInt64 amount, volatile SInt64 *address) -> returns old value */
Entry(OSAddAtomic64)
	push	{r4, r5, r6, r7}
1:
	ldrexd	r4, r5, [r2]
	adds	r6, r4, r0
	adc	r7, r5, r1
	strexd	r3, r6, r7, [r2]
	cmp	r3, #0
	bne	1b
	dmb	sy
	mov	r0, r4
	mov	r1, r5
	pop	{r4, r5, r6, r7}
	bx	lr
