/* rows: every kind of line a table has, comments in them, names of here and of elsewhere. EPL-1.0, our own */
#define near 0x10
	.section .rodata, "a"
here:	.byte 1
	.byte 0x00, 0xff,1 , 12	/* a "comment", with * and // in it */
	.byte 255
	.short 65535, 0x1
	.value 7
	.word 0xffff
	.long 4294967295, 0
	.int 0xFFFFFFFF
	.quad 0xffffffffffffffff, 9223372036854775807
	.long	outside - . + (0)
	.long	outside - . + (4294967295)
	.long outside - . + (0x7)	/* x */
	.long here - . + (5)
	.long here - . + (1)
	.long here - . + (9)
	.long inner - . + (5)
	.long inner - . + (6)
	.long merged - . + (0)
	.long merged - . + (1)
	.quad outside - . + (3)
	.quad outside - . + (2)
	.long __LINE__, near
	.byte 2
	.byte 3
	.text
	.globl inner
inner:	ret
	.byte 2
	.byte 3
	.balign 16
	ret
	.section .rodata.str1.1,"aMS",@progbits,1
merged:	.string "ab"
