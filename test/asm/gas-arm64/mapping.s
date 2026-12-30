// What stands where, code or data, as GNU as marks it for AArch64: $x and $d. Arbace's own, EPL-1.0.
	.byte 1
odd:	nop				// code behind data is aligned, and the padding is told apart
	.long 2
	.byte 3
	.balign 8			// a padding of code whose first bytes are no instruction
	nop
	.balign 16, 0			// a fill of its own
	.skip 3
	.balign 4
	.org . + 6			// says nothing
	.uleb128 last - odd		// a size found late
	nop
	.balign 2
	.inst 0xd503201f
last:
	.data
	.long 1				// data where data is expected: nothing
	.balign 8			// but an alignment, or a room, says it
	.quad 2
	.inst 0xd503201f		// not aligned here
	.byte 1
	.inst 0xd503201f
	.bss
	.skip 4
	.section .words,"a",@progbits
	.ascii "ab"
	.section .code_in_data,"aw",@progbits
	.byte 5
	.inst 0xd503201f		// what stood before was data after all
	.section .late,"ax",@progbits
	.org 8
	nop
	.section .rooms,"awT",@nobits
room:	.skip 8
