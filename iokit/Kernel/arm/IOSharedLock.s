#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

ENTRY2(ev_try_lock, IOTryLock)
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

ENTRY2(ev_unlock, IOUnlock)
	dmb	sy
	mov	r1, #0
	str	r1, [r0]
	dsb	sy
	sev
	bx	lr
