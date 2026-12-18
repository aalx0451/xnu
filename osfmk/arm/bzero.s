#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

/* void bzero(void *dst, size_t len) */
ENTRY2(bzero, blkclr)
	.globl	EXT(__bzero)
LEXT(__bzero)
	cmp	r1, #0
	bxeq	lr
	mov	r2, #0
	tst	r0, #3
	bne	2f
	mov	r3, #0
1:
	cmp	r1, #8
	blo	2f
	stmia	r0!, {r2, r3}
	sub	r1, r1, #8
	b	1b
2:
	cmp	r1, #0
	bxeq	lr
3:
	strb	r2, [r0], #1
	subs	r1, r1, #1
	bne	3b
	bx	lr

/* void *memset(void *dst, int ch, size_t len) */
Entry(memset)
	push	{r0, lr}
	and	r1, r1, #0xff
1:
	cmp	r2, #0
	beq	2f
	strb	r1, [r0], #1
	subs	r2, r2, #1
	b	1b
2:
	pop	{r0, pc}
