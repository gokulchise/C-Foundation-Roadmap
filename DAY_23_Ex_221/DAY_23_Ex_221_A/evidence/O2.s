	.file	"main.c"
	.text
	.p2align 4
	.globl	TwoReads
	.type	TwoReads, @function
TwoReads:
.LFB8:
	.cfi_startproc
	movl	reg(%rip), %edx
	movl	reg(%rip), %eax
	shrl	$4, %eax
	andl	$15, %edx
	andl	$15, %eax
	addl	%edx, %eax
	ret
	.cfi_endproc
.LFE8:
	.size	TwoReads, .-TwoReads
	.p2align 4
	.globl	Snapshot
	.type	Snapshot, @function
Snapshot:
.LFB9:
	.cfi_startproc
	movl	reg(%rip), %edx
	movl	%edx, %eax
	andl	$15, %edx
	shrl	$4, %eax
	andl	$15, %eax
	addl	%edx, %eax
	ret
	.cfi_endproc
.LFE9:
	.size	Snapshot, .-Snapshot
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"TwoReads()==15U"
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align 8
.LC1:
	.string	"/mnt/data/c_mastery_217_236/day23/ex221/main.c"
	.section	.rodata.str1.1
.LC2:
	.string	"%s:%d: FAIL: %s\n"
.LC3:
	.string	"Snapshot()==15U"
.LC4:
	.string	"Snapshot nibble sum=%u\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB10:
	.cfi_startproc
	subq	$8, %rsp
	.cfi_def_cfa_offset 16
	movl	reg(%rip), %edx
	movl	reg(%rip), %eax
	shrl	$4, %eax
	andl	$15, %edx
	andl	$15, %eax
	addl	%edx, %eax
	cmpl	$15, %eax
	jne	.L9
	movl	reg(%rip), %edx
	movl	%edx, %eax
	andl	$15, %edx
	shrl	$4, %eax
	andl	$15, %eax
	addl	%edx, %eax
	cmpl	$15, %eax
	jne	.L10
	movl	reg(%rip), %eax
	leaq	.LC4(%rip), %rdi
	movl	%eax, %esi
	andl	$15, %eax
	shrl	$4, %esi
	andl	$15, %esi
	addl	%eax, %esi
	xorl	%eax, %eax
	call	printf@PLT
	xorl	%eax, %eax
	addq	$8, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 8
	ret
.L9:
	.cfi_restore_state
	leaq	.LC0(%rip), %r8
	movl	$18, %ecx
.L8:
	movq	stderr(%rip), %rdi
	leaq	.LC1(%rip), %rdx
	leaq	.LC2(%rip), %rsi
	xorl	%eax, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L10:
	leaq	.LC3(%rip), %r8
	movl	$19, %ecx
	jmp	.L8
	.cfi_endproc
.LFE10:
	.size	main, .-main
	.globl	reg
	.data
	.align 4
	.type	reg, @object
	.size	reg, 4
reg:
	.long	165
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
