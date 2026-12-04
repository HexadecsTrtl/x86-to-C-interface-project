section .data
	zero dq 0x0

section .text
bits 64
default rel

global asm_dot_product

; function: asm_dot_product(int n, const double A, const double B, double *sdot);
; n = RCX, A = RDX, B = R8, sdot = R9

asm_dot_product:
	movsd xmm0, [zero]	; xmm0 = 0
	xor rax, rax		; rax = 0
	mov ecx, ecx		; ecx = n


L1:
	movsd xmm1, [rdx + rax * 8]		; Load A[i] into xmm1
	mulsd xmm1, [r8 + rax * 8]		; Multiply xmm1 by B[i]

	addsd xmm0, xmm1	; Add to xmm0

	; Increment, Compare, & Loop
	inc rax
	cmp rax, rcx
	jl L1
		
done:
	movsd [r9], xmm0
	ret