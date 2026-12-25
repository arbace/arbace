# riscv-gcc-1225 (doc/core/SPEC.md §44.6): gcc 16.2.0's switch-jump.c at -Os under medlow, linked by GNU ld 2.45.1 (gcc/README.md): the
# dispatch's table address made by a c.lui in the prologue and an addi fifteen instructions on, the saves between.
# linked: gcc/switch-jump.rv64gc.Os.medlow 85ad393e6cbc511f221744a8656ecaa8a45a890fa0f6b3306f3a6cd18633e73b
# exit: 28
# stdout: "op: 107 93 700 14 2 12800 0 4 103 99 -1\nvm: 7 35 1225 175 -172\n"
