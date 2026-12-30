	.section .setup, "ax", %progbits
	.8byte 5, 6, 7
	.section .marks, "ao", %progbits, .setup
	.8byte .setup + 0x40
	.section .text, "ax", %progbits
main_b:	.8byte 8
	.section .marks, "ao", %progbits, .text
	.8byte main_b + 0x50
	.section .alone, "ax", %progbits
	.8byte 9
	.section .marks, "ao", %progbits, .alone
	.8byte .alone + 0x60
