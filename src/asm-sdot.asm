section .text
global s_sdotfunc

s_sdotfunc:
	xorps xmm0, xmm0
	xor r9d, r9d

.loop:
	movss xmm1, [rcx + r9 * 4]
	movss xmm2, [rdx + r9 * 4]

	mulss xmm1, xmm2
	addss xmm0, xmm1

	inc r9d
	cmp r8d, r9d
	jg .loop

.done:
	ret
