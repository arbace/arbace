# RV6's own test (doc/asm/RISCV64-SURVEY.md §3.4's probe P4, §14's RV6): a static program whose call the linker relaxes.
# With relaxation the call's auipc+jalr becomes one jal: .text is 26 bytes (7 instructions, the ret compressed);
# without (--no-relax) the pair stays: 30 bytes. The verdicts are the probe's, stated here; the views are Arbace's.
# RUN: llvm-mc -filetype=obj -triple=riscv64 -mattr=+c,+relax %s -o %t.o
# RUN: ld.lld %t.o -o %t
# RUN: llvm-objdump -h %t | FileCheck %s --check-prefix=RELAX
# RUN: llvm-objdump -d --no-show-raw-insn -M no-aliases %t | FileCheck %s --check-prefix=CODE
# RUN: ld.lld --no-relax %t.o -o %t.nr
# RUN: llvm-objdump -h %t.nr | FileCheck %s --check-prefix=NORELAX
# RUN: llvm-objdump -d --no-show-raw-insn -M no-aliases %t.nr | FileCheck %s --check-prefix=NOCODE

# RELAX:   .text         0000001a
# NORELAX: .text         0000001e

# CODE:      <_start>:
# CODE-NEXT:   jal ra, {{.*}} <f>
# CODE-NEXT:   addi a7, zero, 0x5d
# CODE-NEXT:   ecall
# CODE:      <f>:
# CODE-NEXT:   auipc t0, {{.*}}
# CODE-NEXT:   addi t0, t0,
# CODE-NEXT:   addi a0, zero, 0x2a
# CODE-NEXT:   c.jr ra

# NOCODE:      <_start>:
# NOCODE-NEXT:   auipc ra, 0x0
# NOCODE-NEXT:   jalr ra, {{.*}}(ra) <f>
# NOCODE-NEXT:   addi a7, zero, 0x5d
# NOCODE-NEXT:   ecall

  .globl _start
_start:
  call f
  li a7, 93
  ecall

f:
  lla t0, msg
  li a0, 42
  ret

  .section .rodata
msg:
  .asciz "hello"
