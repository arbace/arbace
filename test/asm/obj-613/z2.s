# Review 613's F3: whole ISA strings in .option arch and .attribute arch, the mapping symbols' Zcd.
.option arch, rv64imafdc
addi a0, a0, 1
.option arch, rv64imac
addi a0, a0, 1
.attribute arch, "rv64imafdc_zicsr"
nop
