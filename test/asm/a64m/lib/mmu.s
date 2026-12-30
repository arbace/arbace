# a64m's small kernels' translation tables (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing (`# with: lib/virt.s lib/mmu.s`).
# Below: the first GiB is the devices', the second is memory, each as it is, the kernel's alone. A table of 512 pages, `ptes`, empty at first, is seen
# at 0xffff000000000000 by TTBR1 and at 0x0000008000000000 by TTBR0. The entries of `l2` and `l1`, but for the first of each, are the program's.
#   mmu_on             translation on, from there on
#   put(x0, x1)        ptes[x0] = x1, and the TLB told
	.text
	.globl	mmu_on, put, ptes, l2, l1, l0high
mmu_on:	adr	x9, l1
	orr	x9, x9, #3
	adr	x10, l0high
	str	x9, [x10]
	adr	x10, l0low
	str	x9, [x10, #8]
	adr	x9, l1low
	orr	x9, x9, #3
	str	x9, [x10]
	adr	x9, l2
	orr	x9, x9, #3
	adr	x10, l1
	str	x9, [x10]
	adr	x9, ptes
	orr	x9, x9, #3
	adr	x10, l2
	str	x9, [x10]
	mov	x9, #0xff04			// attribute 0 a device, 1 memory with every cache
	msr	mair_el1, x9
	ldr	x9, =0x00000012b5103510		// 48 bits both halves, 4 KiB both, 40 bits out, ASIDs of 16 bits
	msr	tcr_el1, x9
	adr	x9, l0low
	msr	ttbr0_el1, x9
	adr	x9, l0high
	msr	ttbr1_el1, x9
	tlbi	vmalle1
	dsb	sy
	isb
	mrs	x9, sctlr_el1
	mov	x10, #0x1005			// M, C, I
	orr	x9, x9, x10
	msr	sctlr_el1, x9
	isb
	ret

put:	adr	x9, ptes
	str	x1, [x9, x0, lsl #3]
	dsb	ishst
	tlbi	vmalle1is
	dsb	ish
	isb
	ret

	.ltorg
	.balign	4096
l0low:	.fill	512, 8, 0
l0high:	.fill	512, 8, 0
l1low:	.quad	0x0060000000000401		// the devices: no execution
	.quad	0x0040000040000705		// memory: the kernel's, for all use
	.balign	4096
l1:	.fill	512, 8, 0
l2:	.fill	512, 8, 0
ptes:	.fill	512, 8, 0
