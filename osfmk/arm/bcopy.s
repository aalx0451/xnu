#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

/* void bcopy(const void *src, void *dst, size_t len) */
Entry(bcopy)
	mov	r3, r0
	mov	r0, r1
	mov	r1, r3
	b	EXT(memmove)

/* void *memcpy(void *dst, const void *src, size_t len) */
/* void *memmove(void *dst, const void *src, size_t len) */
ENTRY2(memcpy, memmove)
	cmp	r2, #0
	bxeq	lr
	cmp	r0, r1
	bxeq	lr
	push	{r0, lr}
	blo	L_fwd
	add	r3, r1, r2
	cmp	r0, r3
	blo	L_bwd
L_fwd:
	cmp	r2, #16
	blo	L_fwd_bytes
	orr	r3, r0, r1
	tst	r3, #3
	bne	L_fwd_bytes
1:
	ldmia	r1!, {r3, r12}
	stmia	r0!, {r3, r12}
	sub	r2, r2, #8
	cmp	r2, #8
	bhs	1b
L_fwd_bytes:
	cmp	r2, #0
	beq	L_done
2:
	ldrb	r3, [r1], #1
	strb	r3, [r0], #1
	subs	r2, r2, #1
	bne	2b
L_done:
	pop	{r0, pc}

L_bwd:
	add	r0, r0, r2
	add	r1, r1, r2
1:
	ldrb	r3, [r1, #-1]!
	strb	r3, [r0, #-1]!
	subs	r2, r2, #1
	bne	1b
	pop	{r0, pc}
