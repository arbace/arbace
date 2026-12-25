# riscv-gcc-1225 (doc/core/SPEC.md §44.6): gcc 16.2.0's switch-jump.c at -O2 under medlow, linked by GNU ld 2.45.1 (gcc/README.md): a jump
# table over 0..9 and an interpreter's dispatch on characters, each case by no name. The output is worked out in the source's header.
# linked: gcc/switch-jump.rv64gc.O2.medlow 05267b512f4502c24ba4b4ed823836ea47a4747962091902cf021eea77ee8836
# exit: 28
# stdout: "op: 107 93 700 14 2 12800 0 4 103 99 -1\nvm: 7 35 1225 175 -172\n"
