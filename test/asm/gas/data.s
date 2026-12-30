# (kasm-1226) data directives, sections and what an object always has
	.type early STT_FUNC
	.type early2, STT_FUNC
	.incbin "data.bin"
	.incbin "data.bin", 3
	.incbin "data.bin", 3, 4
	.section .rodata.str1.1,"aMS",@progbits,1
s:	.string "one", "two"
	.asciz "three"
	.ascii "x\n\t\"\\\101\0"
	.section .init.data,"aw"
	.balign 16
	.octa 0x00112233445566778899aabbccddeeff
	.quad -1, 0x8000000000000000
	.long 'a', 1+2*3, ~0, 1<<4|1
	.value 1
	.short -1
	.byte 255, -128
	.skip 3
	.skip 2, 0x55
	.zero 4
	.fill 3, 2, 0x1234
	.space 1
	.section .foo,"ax",@progbits
early:	ret
early2:	ret
	.size early, .-early
	.size early2, .-early2
	.pushsection .discard,"a"
	.long early2-., s
	.popsection
	.pushsection .grp,"ax",@progbits
	ret
	.popsection
	.bss
	.balign 64
	.globl room
room:	.skip 100
	.type room, @object
	.size room, .-room
	.section .note.GNU-stack,"",@progbits
	.altmacro
	.macro each n
	.byte n
	.if n
	each %(n-1)
	.endif
	.endm
	.noaltmacro
	.data
	.altmacro
	each 5
	.noaltmacro
	.irp r, 1, 2, 3
	.byte \r
	.endr
	.rept 3
	.byte 7
	.endr
	.subsection 2
	.byte 2
	.subsection 1
	.byte 1
	.previous
	.byte 0
	.equ here, .
	.long here-early2x
early2x:
