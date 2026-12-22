# Queue 875 (after-tag 225): the personality symbol a debug build of a #![no_std] program with -C panic=abort still names in its
# unwind tables (core's own debug code), which std would define; never called: bin/core-kernel c2r-rustc links it
	.globl	rust_eh_personality
rust_eh_personality:
	ud2
