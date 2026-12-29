	.file	"main.c"
	.text
	.globl	Reference
	.type	Reference, @function
Reference:
.LFB0:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	movq	%rdi, -24(%rbp)
	movq	%rsi, -32(%rbp)
	movl	%edx, -36(%rbp)
	movl	%ecx, -40(%rbp)
	movl	$0, -4(%rbp)
	movq	$0, -16(%rbp)
	jmp	.L2
.L3:
	movq	-16(%rbp), %rax
	leaq	0(,%rax,4), %rdx
	movq	-24(%rbp), %rax
	addq	%rdx, %rax
	movl	(%rax), %edx
	movl	-36(%rbp), %eax
	addl	%edx, %eax
	imull	-40(%rbp), %eax
	addl	%eax, -4(%rbp)
	addq	$1, -16(%rbp)
.L2:
	movq	-16(%rbp), %rax
	cmpq	-32(%rbp), %rax
	jb	.L3
	movl	-4(%rbp), %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	Reference, .-Reference
	.globl	Hoisted
	.type	Hoisted, @function
Hoisted:
.LFB1:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	movq	%rdi, -40(%rbp)
	movq	%rsi, -48(%rbp)
	movl	%edx, -52(%rbp)
	movl	%ecx, -56(%rbp)
	movl	$0, -4(%rbp)
	movl	-52(%rbp), %eax
	imull	-56(%rbp), %eax
	movl	%eax, -20(%rbp)
	movq	$0, -16(%rbp)
	jmp	.L6
.L7:
	movq	-16(%rbp), %rax
	leaq	0(,%rax,4), %rdx
	movq	-40(%rbp), %rax
	addq	%rdx, %rax
	movl	(%rax), %eax
	imull	-56(%rbp), %eax
	movl	%eax, %edx
	movl	-20(%rbp), %eax
	addl	%edx, %eax
	addl	%eax, -4(%rbp)
	addq	$1, -16(%rbp)
.L6:
	movq	-16(%rbp), %rax
	cmpq	-48(%rbp), %rax
	jb	.L7
	movl	-4(%rbp), %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE1:
	.size	Hoisted, .-Hoisted
	.section	.rodata
	.align 8
.LC0:
	.string	"Reference(a,4,5,g)==Hoisted(a,4,5,g)"
	.align 8
.LC1:
	.string	"/mnt/data/c_mastery_217_236/day23/ex220/main.c"
.LC2:
	.string	"%s:%d: FAIL: %s\n"
.LC3:
	.string	"Hoisted(a,3,5,2)==150U"
	.align 8
.LC4:
	.string	"Sum=%u; 100 equivalence cases PASS\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB2:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	pushq	%rbx
	subq	$40, %rsp
	.cfi_offset 3, -24
	movl	$10, -48(%rbp)
	movl	$20, -44(%rbp)
	movl	$30, -40(%rbp)
	movl	$-1, -36(%rbp)
	movl	$0, -20(%rbp)
	jmp	.L10
.L12:
	movl	-20(%rbp), %edx
	leaq	-48(%rbp), %rax
	movl	%edx, %ecx
	movl	$5, %edx
	movl	$4, %esi
	movq	%rax, %rdi
	call	Reference
	movl	%eax, %ebx
	movl	-20(%rbp), %edx
	leaq	-48(%rbp), %rax
	movl	%edx, %ecx
	movl	$5, %edx
	movl	$4, %esi
	movq	%rax, %rdi
	call	Hoisted
	cmpl	%eax, %ebx
	je	.L11
	movq	stderr(%rip), %rax
	leaq	.LC0(%rip), %r8
	movl	$22, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L11:
	addl	$1, -20(%rbp)
.L10:
	cmpl	$99, -20(%rbp)
	jbe	.L12
	leaq	-48(%rbp), %rax
	movl	$2, %ecx
	movl	$5, %edx
	movl	$3, %esi
	movq	%rax, %rdi
	call	Hoisted
	cmpl	$150, %eax
	je	.L13
	movq	stderr(%rip), %rax
	leaq	.LC3(%rip), %r8
	movl	$23, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L13:
	leaq	-48(%rbp), %rax
	movl	$2, %ecx
	movl	$5, %edx
	movl	$3, %esi
	movq	%rax, %rdi
	call	Hoisted
	movl	%eax, %esi
	leaq	.LC4(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
	movl	$0, %eax
	movq	-8(%rbp), %rbx
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE2:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
