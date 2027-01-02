# a library that defines none of the names the program asks for
	.text
	.globl other_way
	.type other_way, @function
other_way: ret
	.size other_way, .-other_way
	# (open-library's script, by which it is linked, has a header for thread-locals)
	.section .tdata, "awT", @progbits
	.globl other_apart
	.type other_apart, @object
	.size other_apart, 4
other_apart: .long 1
