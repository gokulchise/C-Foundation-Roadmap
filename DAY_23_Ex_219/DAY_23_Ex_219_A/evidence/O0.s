	.file	"main.c"
	.text
	.globl	Compute
	.type	Compute, @function
Compute:
.LFB0:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	movl	$42, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	Compute, .-Compute
	.section	.rodata
.LC0:
	.string	"Compute()==42U"
	.align 8
.LC1:
	.string	"/mnt/data/c_mastery_217_236/day23/ex219/main.c"
.LC2:
	.string	"%s:%d: FAIL: %s\n"
.LC3:
	.string	"Constant result=%u\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB1:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	call	Compute
	cmpl	$42, %eax
	je	.L4
	movq	stderr(%rip), %rax
	leaq	.LC0(%rip), %r8
	movl	$10, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L4:
	call	Compute
	movl	%eax, %esi
	leaq	.LC3(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
	movl	$0, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE1:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
