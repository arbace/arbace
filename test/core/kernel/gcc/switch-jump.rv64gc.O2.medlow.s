	.file	"switch-jump.c"
	.option nopic
	.attribute arch, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zca1p0_zcd1p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
 #APP
	.pushsection .text
.globl _start
_start:
.option push
.option norelax
  la gp, __global_pointer$
.option pop
  call main
  li a7, 93
  ecall
.popsection

 #NO_APP
	.align	1
	.type	put_str, @function
put_str:
	lbu	a5,0(a0)
	mv	a1,a0
	li	a2,0
	beq	a5,zero,.L2
.L3:
	addi	a2,a2,1
	add	a5,a1,a2
	lbu	a5,0(a5)
	bne	a5,zero,.L3
.L2:
	li	a0,1
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	ret
	.size	put_str, .-put_str
	.align	1
	.type	op, @function
op:
	li	a5,9
	bgtu	a0,a5,.L20
	lui	a4,%hi(.L10)
	slli	a5,a0,2
	addi	a4,a4,%lo(.L10)
	add	a5,a5,a4
	lw	a5,0(a5)
	jr	a5
	.section	.rodata
	.align	2
	.align	2
.L10:
	.word	.L19
	.word	.L18
	.word	.L17
	.word	.L16
	.word	.L15
	.word	.L14
	.word	.L13
	.word	.L12
	.word	.L11
	.word	.L9
	.text
.L11:
	or	a0,a1,a2
	ret
.L9:
	xor	a0,a1,a2
	ret
.L19:
	add	a0,a1,a2
	ret
.L18:
	sub	a0,a1,a2
	ret
.L17:
	mul	a0,a1,a2
	ret
.L16:
	div	a0,a1,a2
	ret
.L15:
	rem	a0,a1,a2
	ret
.L14:
	sll	a0,a1,a2
	ret
.L13:
	sra	a0,a1,a2
	ret
.L12:
	and	a0,a1,a2
	ret
.L20:
	li	a0,-1
	ret
	.size	op, .-op
	.align	1
	.type	vm.constprop.0, @function
vm.constprop.0:
	addi	sp,sp,-160
	lui	a6,%hi(.LANCHOR0)
	lui	t5,%hi(.L24)
	addi	a6,a6,%lo(.LANCHOR0)
	addi	t5,t5,%lo(.L24)
	li	t1,0
	addi	t3,sp,32
	li	t4,73
	li	t0,32
	addi	t6,sp,8
.L37:
	lbu	a4,0(a6)
	addiw	a5,a4,-42
	andi	a5,a5,0xff
	bgtu	a5,t4,.L33
	slli	a5,a5,2
	add	a5,t5,a5
	lw	a5,0(a5)
	jr	a5
	.section	.rodata
	.align	2
	.align	2
.L24:
	.word	.L32
	.word	.L31
	.word	.L33
	.word	.L30
	.word	.L33
	.word	.L29
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L28
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L27
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L33
	.word	.L26
	.word	.L25
	.word	.L33
	.word	.L23
	.text
.L26:
	li	a0,1
	sb	t0,8(sp)
	mv	a2,a0
	mv	a1,t6
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	addiw	a5,t1,-1
	slli	a5,a5,3
	add	a5,t3,a5
	ld	a5,0(a5)
	addi	a3,sp,31
	blt	a5,zero,.L41
	li	a4,-858992640
	addi	a4,a4,-819
	slli	a7,a4,32
	add	a7,a7,a4
	li	t2,9
.L36:
	mulhu	a1,a5,a7
	mv	a0,a5
	mv	a2,a3
	addi	a3,a3,-1
	srli	a1,a1,3
	slli	a4,a1,2
	add	a4,a4,a1
	slli	a4,a4,1
	sub	a5,a5,a4
	addiw	a5,a5,48
	sb	a5,1(a3)
	mv	a5,a1
	bgtu	a0,t2,.L36
.L44:
	subw	a2,a2,t6
	li	a5,24
	add	a1,t6,a2
	li	a0,1
	subw	a2,a5,a2
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
.L33:
	addi	a6,a6,1
	j	.L37
.L28:
	slli	a5,t1,3
	addiw	a4,a4,-48
	add	a5,t3,a5
	sd	a4,0(a5)
	addiw	t1,t1,1
	addi	a6,a6,1
	j	.L37
.L23:
	addiw	a4,t1,-2
	slli	a4,a4,3
	addiw	a5,t1,-1
	add	a4,t3,a4
	slli	a5,a5,3
	ld	a2,0(a4)
	add	a5,t3,a5
	ld	a3,0(a5)
	sd	a2,0(a5)
	addi	a6,a6,1
	sd	a3,0(a4)
	j	.L37
.L27:
	addiw	a5,t1,-1
	slli	a5,a5,3
	add	a5,t3,a5
	ld	a4,0(a5)
	slli	a5,t1,3
	add	a5,t3,a5
	sd	a4,0(a5)
	addiw	t1,t1,1
	addi	a6,a6,1
	j	.L37
.L25:
	addiw	t1,t1,-1
	slli	t1,t1,3
	add	t3,t3,t1
	ld	a0,0(t3)
	addi	sp,sp,160
	jr	ra
.L29:
	addiw	a2,t1,-1
	addiw	a5,t1,-2
	slli	a5,a5,3
	slli	a3,a2,3
	add	a5,t3,a5
	add	a3,t3,a3
	ld	a4,0(a5)
	ld	a3,0(a3)
	mv	t1,a2
	addi	a6,a6,1
	div	a4,a4,a3
	sd	a4,0(a5)
	j	.L37
.L30:
	addiw	a2,t1,-1
	addiw	a5,t1,-2
	slli	a5,a5,3
	slli	a3,a2,3
	add	a5,t3,a5
	add	a3,t3,a3
	ld	a4,0(a5)
	ld	a3,0(a3)
	mv	t1,a2
	addi	a6,a6,1
	sub	a4,a4,a3
	sd	a4,0(a5)
	j	.L37
.L31:
	addiw	a2,t1,-1
	addiw	a5,t1,-2
	slli	a5,a5,3
	slli	a3,a2,3
	add	a5,t3,a5
	add	a3,t3,a3
	ld	a4,0(a5)
	ld	a3,0(a3)
	mv	t1,a2
	addi	a6,a6,1
	add	a4,a4,a3
	sd	a4,0(a5)
	j	.L37
.L32:
	addiw	a2,t1,-1
	addiw	a5,t1,-2
	slli	a5,a5,3
	slli	a3,a2,3
	add	a5,t3,a5
	add	a3,t3,a3
	ld	a4,0(a5)
	ld	a3,0(a3)
	mv	t1,a2
	addi	a6,a6,1
	mul	a4,a4,a3
	sd	a4,0(a5)
	j	.L37
.L41:
	li	a4,45
	sb	a4,8(sp)
	mv	a0,a2
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	li	a4,-858992640
	addi	a4,a4,-819
	slli	a7,a4,32
	neg	a5,a5
	add	a7,a7,a4
	li	t2,9
.L35:
	mulhu	a4,a5,a7
	mv	a0,a5
	mv	a2,a3
	addi	a3,a3,-1
	srli	a4,a4,3
	slli	a1,a4,2
	add	a1,a1,a4
	slli	a1,a1,1
	sub	a5,a5,a1
	addiw	a5,a5,48
	sb	a5,1(a3)
	mv	a5,a4
	bgtu	a0,t2,.L35
	j	.L44
	.size	vm.constprop.0, .-vm.constprop.0
	.align	1
	.globl	memcpy
	.type	memcpy, @function
memcpy:
	beq	a2,zero,.L46
	add	a2,a0,a2
	mv	a5,a0
.L47:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a2,a5,.L47
.L46:
	ret
	.size	memcpy, .-memcpy
	.align	1
	.globl	memmove
	.type	memmove, @function
memmove:
	bgeu	a0,a1,.L53
	beq	a2,zero,.L54
	add	a2,a0,a2
	mv	a5,a0
.L55:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a2,a5,.L55
	ret
.L53:
	beq	a2,zero,.L54
	add	a1,a1,a2
	add	a2,a0,a2
.L56:
	lbu	a5,-1(a1)
	addi	a2,a2,-1
	addi	a1,a1,-1
	sb	a5,0(a2)
	bne	a0,a2,.L56
.L54:
	ret
	.size	memmove, .-memmove
	.align	1
	.globl	memset
	.type	memset, @function
memset:
	beq	a2,zero,.L66
	add	a2,a0,a2
	mv	a5,a0
.L67:
	addi	a5,a5,1
	sb	a1,-1(a5)
	bne	a2,a5,.L67
.L66:
	ret
	.size	memset, .-memset
	.align	1
	.globl	memcmp
	.type	memcmp, @function
memcmp:
	add	a3,a0,a2
	bne	a2,zero,.L76
	j	.L77
.L75:
	beq	a0,a3,.L77
.L76:
	lbu	a4,0(a0)
	lbu	a5,0(a1)
	addi	a0,a0,1
	addi	a1,a1,1
	beq	a4,a5,.L75
	li	a0,1
	bgeu	a4,a5,.L74
	li	a0,-1
	ret
.L77:
	li	a0,0
	ret
.L74:
	ret
	.size	memcmp, .-memcmp
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align	3
.LC2:
	.string	"op:"
	.align	3
.LC3:
	.string	"vm:"
	.section	.text.startup,"ax",@progbits
	.align	1
	.globl	main
	.type	main, @function
main:
	lui	a0,%hi(.LC2)
	addi	sp,sp,-128
	lui	a5,%hi(vb)
	lui	a4,%hi(va)
	addi	a0,a0,%lo(.LC2)
	sd	s0,112(sp)
	sd	s1,104(sp)
	sd	s2,96(sp)
	sd	s3,88(sp)
	sd	s4,80(sp)
	sd	s5,72(sp)
	ld	s4,%lo(va)(a4)
	sd	s6,64(sp)
	ld	s3,%lo(vb)(a5)
	sd	s7,56(sp)
	sd	s8,48(sp)
	sd	s9,40(sp)
	sd	ra,120(sp)
	call	put_str
	li	a5,-858992640
	addi	a5,a5,-819
	slli	s6,a5,32
	add	s6,s6,a5
	addi	s9,sp,8
	li	s8,0
	li	s2,32
	li	s7,9
	li	s1,24
	li	s5,45
	li	s0,11
.L86:
	li	a0,1
	sb	s2,8(sp)
	mv	a2,a0
	mv	a1,s9
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	mv	a1,s4
	mv	a2,s3
	mv	a0,s8
	call	op
	mv	a5,a0
	addi	a1,sp,31
	blt	a0,zero,.L93
.L85:
	mulhu	a4,a5,s6
	mv	a0,a5
	mv	a2,a1
	addi	a1,a1,-1
	srli	a4,a4,3
	slli	a3,a4,2
	add	a3,a3,a4
	slli	a3,a3,1
	sub	a5,a5,a3
	addiw	a5,a5,48
	sb	a5,1(a1)
	mv	a5,a4
	bgtu	a0,s7,.L85
	subw	a2,a2,s9
	add	a1,s9,a2
	li	a0,1
	subw	a2,s1,a2
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	addiw	s8,s8,1
	bne	s8,s0,.L86
.L94:
	li	s0,10
	li	a0,1
	sb	s0,8(sp)
	mv	a2,a0
	mv	a1,s9
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	lui	a0,%hi(.LC3)
	addi	a0,a0,%lo(.LC3)
	call	put_str
	call	vm.constprop.0
	mv	a5,a0
	li	a0,1
	sb	s0,8(sp)
	mv	a1,s9
	mv	a2,a0
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	ld	ra,120(sp)
	ld	s0,112(sp)
	ld	s1,104(sp)
	ld	s2,96(sp)
	ld	s3,88(sp)
	ld	s4,80(sp)
	ld	s5,72(sp)
	ld	s6,64(sp)
	ld	s7,56(sp)
	ld	s8,48(sp)
	ld	s9,40(sp)
	addiw	a0,a5,200
	addi	sp,sp,128
	jr	ra
.L93:
	li	a0,1
	sb	s5,8(sp)
	mv	a2,a0
	mv	a1,s9
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	neg	a5,a5
	addi	a1,sp,31
.L83:
	mulhu	a4,a5,s6
	mv	a0,a5
	mv	a2,a1
	addi	a1,a1,-1
	srli	a4,a4,3
	slli	a3,a4,2
	add	a3,a3,a4
	slli	a3,a3,1
	sub	a5,a5,a3
	addiw	a5,a5,48
	sb	a5,1(a1)
	mv	a5,a4
	bgtu	a0,s7,.L83
	subw	a2,a2,s9
	add	a1,s9,a2
	li	a0,1
	subw	a2,s1,a2
	li	a7,64
 #APP
# 16 "rt.h" 1
	ecall
# 0 "" 2
 #NO_APP
	addiw	s8,s8,1
	bne	s8,s0,.L86
	j	.L94
	.size	main, .-main
	.section	.rodata
	.align	3
	.set	.LANCHOR0,. + 0
	.type	prog, @object
	.size	prog, 21
prog:
	.string	"34+p5*pd*p92-/p3s-pq"
	.section	.sdata,"aw"
	.align	3
	.type	vb, @object
	.size	vb, 8
vb:
	.dword	7
	.type	va, @object
	.size	va, 8
va:
	.dword	100
	.ident	"GCC: (Alpine Linux) 16.2.0"
	.section	.note.GNU-stack,"",@progbits
