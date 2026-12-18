#include <arm/asm.h>

	.syntax unified
	.code 32
	.text

Entry(setjmp)
Entry(_setjmp)
	stmia	r0, {r4-r11, sp, lr}
	mov	r0, #0
	bx	lr

Entry(longjmp)
Entry(_longjmp)
	ldmia	r0, {r4-r11, sp, lr}
	movs	r0, r1
	moveq	r0, #1
	bx	lr
