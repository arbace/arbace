/* Records that stand in the order of the code they speak of ("o"), all in one section by the script. */
	.section .text.last, "ax", %progbits
tail_a:	.8byte 1
	.section .marks, "ao", %progbits, .text.last
	.8byte tail_a + 0x10
	.section .setup, "ax", %progbits
	.8byte 4
	.section .marks, "ao", %progbits, .setup
	.8byte .setup + 0x30
	.section .text, "ax", %progbits
main_a:	.8byte 2, 3
	.section .marks, "ao", %progbits, .text
	.8byte main_a + 0x20
	.8byte main_a + 0x21
