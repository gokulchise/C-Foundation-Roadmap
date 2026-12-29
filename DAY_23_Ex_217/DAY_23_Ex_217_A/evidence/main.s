	.file	"main.c"
	.text
	.section	.rodata
.LC0:
	.string	"CONVERT(value)==500U"
	.align 8
.LC1:
	.string	"/mnt/data/c_mastery_217_236/day23/ex217/main.c"
.LC2:
	.string	"%s:%d: FAIL: %s\n"
.LC3:
	.string	"Scaled=%u\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB0:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$16, %rsp
	movl	$125, -4(%rbp)
	movl	-4(%rbp), %eax
	sall	$2, %eax
	cmpl	$500, %eax
	je	.L2
	movq	stderr(%rip), %rax
	leaq	.LC0(%rip), %r8
	movl	$7, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L2:
	movl	-4(%rbp), %eax
	sall	$2, %eax
	movl	%eax, %esi
	leaq	.LC3(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
	movl	$0, %eax
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
