	.file	"main.c"
	.text
	.globl	reg
	.data
	.align 4
	.type	reg, @object
	.size	reg, 4
reg:
	.long	165
	.text
	.globl	TwoReads
	.type	TwoReads, @function
TwoReads:
.LFB0:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	movl	reg(%rip), %eax
	andl	$15, %eax
	movl	%eax, -4(%rbp)
	movl	reg(%rip), %eax
	shrl	$4, %eax
	andl	$15, %eax
	movl	%eax, -8(%rbp)
	movl	-4(%rbp), %edx
	movl	-8(%rbp), %eax
	addl	%edx, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	TwoReads, .-TwoReads
	.globl	Snapshot
	.type	Snapshot, @function
Snapshot:
.LFB1:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	movl	reg(%rip), %eax
	movl	%eax, -4(%rbp)
	movl	-4(%rbp), %eax
	andl	$15, %eax
	movl	%eax, %edx
	movl	-4(%rbp), %eax
	shrl	$4, %eax
	andl	$15, %eax
	addl	%edx, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE1:
	.size	Snapshot, .-Snapshot
	.section	.rodata
.LC0:
	.string	"TwoReads()==15U"
	.align 8
.LC1:
	.string	"/mnt/data/c_mastery_217_236/day23/ex221/main.c"
.LC2:
	.string	"%s:%d: FAIL: %s\n"
.LC3:
	.string	"Snapshot()==15U"
.LC4:
	.string	"Snapshot nibble sum=%u\n"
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
	call	TwoReads
	cmpl	$15, %eax
	je	.L6
	movq	stderr(%rip), %rax
	leaq	.LC0(%rip), %r8
	movl	$18, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L6:
	call	Snapshot
	cmpl	$15, %eax
	je	.L7
	movq	stderr(%rip), %rax
	leaq	.LC3(%rip), %r8
	movl	$19, %ecx
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L7:
	call	Snapshot
	movl	%eax, %esi
	leaq	.LC4(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
	movl	$0, %eax
	popq	%rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE2:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
