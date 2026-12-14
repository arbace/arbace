# RV9's own test (doc/asm/RISCV64-SURVEY.md, "As built: RV9's IFUNC"; RVS71 (a)): STT_GNU_IFUNC in a static, position-dependent
# executable, lld's riscv-ifunc-nonpreemptible.s without -pie (that test's runs are all PIE, :ld-shared) and with a call and
# __rela_iplt_start/_end. ifunc0 has a direct reference (canonical: the symbol becomes its IPLT entry, FUNC of size 0 in .iplt);
# ifunc1 only a GOT reference (its GOT relocation takes the .got.plt slot); ifunc2 both (canonical, and a .got entry holding the
# entry's address); ifunc3 only a call (through its entry, the symbol left IFUNC); ifunc4, a local, none (no entry). Each entry's
# R_RISCV_IRELATIVE is in .rela.dyn (lld 23's getIRelativeSection), its addend the resolver's address after relaxation, its slot 0
# (no --apply-dynamic-relocs). The CHECK lines are ld.lld 23.1.7's outputs for this object, taken by hand on 2026-12-07 (the oracle
# tier's: llvm-mc 23.1.6 and ld.lld 23.1.7 of the host, llvm-readobj, llvm-readelf, llvm-objdump); the check runs Arbace's own.
# RUN: llvm-mc -filetype=obj -triple=riscv64 -mattr=+relax %s -o %t.o
# RUN: ld.lld %t.o -o %t
# RUN: llvm-readobj -r -x .got.plt %t | FileCheck %s --check-prefix=RELOC
# RUN: llvm-readelf -S %t | FileCheck %s --check-prefix=SEC
# RUN: llvm-readelf -s %t | FileCheck %s --check-prefix=SYM
# RUN: llvm-objdump -d --no-show-raw-insn %t | FileCheck %s --check-prefix=DIS

# RELOC:      Section (1) .rela.dyn {
# RELOC-NEXT:   0x132D0 R_RISCV_IRELATIVE - 0x11264
# RELOC-NEXT:   0x132D8 R_RISCV_IRELATIVE - 0x11268
# RELOC-NEXT:   0x132E0 R_RISCV_IRELATIVE - 0x1126C
# RELOC-NEXT:   0x132E8 R_RISCV_IRELATIVE - 0x11270
# RELOC-NEXT: }
# RELOC:      Hex dump of section '.got.plt':
# RELOC-NEXT: 0x000132d0 00000000 00000000 00000000 00000000 ................
# RELOC-NEXT: 0x000132e0 00000000 00000000 00000000 00000000 ................

# SEC:      [ 1] .rela.dyn         RELA            00000000000101c8 0001c8 000060 18   A  0   0  8
# SEC-NEXT: [ 2] .text             PROGBITS        0000000000011228 000228 000050 00  AX  0   0  4
# SEC-NEXT: [ 3] .iplt             PROGBITS        0000000000011280 000280 000040 00  AX  0   0 16
# SEC-NEXT: [ 4] .got              PROGBITS        00000000000122c0 0002c0 000010 00  WA  0   0  8
# SEC-NEXT: [ 5] .relro_padding    NOBITS          00000000000122d0 0002d0 000d30 00  WA  0   0  1
# SEC-NEXT: [ 6] .got.plt          PROGBITS        00000000000132d0 0002d0 000020 00  WA  0   0  8

# SYM:      0000000000011274     0 IFUNC   LOCAL  DEFAULT     2 ifunc4
# SYM-NEXT: 00000000000101c8     0 NOTYPE  LOCAL  HIDDEN      1 __rela_iplt_start
# SYM-NEXT: 0000000000010228     0 NOTYPE  LOCAL  HIDDEN      1 __rela_iplt_end
# SYM-NEXT: 0000000000011228     0 NOTYPE  GLOBAL DEFAULT     2 _start
# SYM-NEXT: 0000000000011260     0 NOTYPE  GLOBAL DEFAULT     2 func
# SYM-NEXT: 0000000000011280     0 FUNC    GLOBAL DEFAULT     3 ifunc0
# SYM-NEXT: 0000000000011268     0 IFUNC   GLOBAL DEFAULT     2 ifunc1
# SYM-NEXT: 00000000000112a0     0 FUNC    GLOBAL DEFAULT     3 ifunc2
# SYM-NEXT: 0000000000011270     0 IFUNC   GLOBAL DEFAULT     2 ifunc3

# DIS:      <_start>:
# DIS-NEXT:   11228: jal 0x11260 <func>
# DIS:      <.L0>:
# DIS-NEXT:   1122c: auipc a0, 0x0
# DIS-NEXT:          addi a0, a0, 0x54
# DIS:      <.L1>:
# DIS-NEXT:   11234: auipc a1, 0x2
# DIS-NEXT:          addi a1, a1, 0xa4
# DIS:      <.L2>:
# DIS-NEXT:   1123c: auipc a2, 0x0
# DIS-NEXT:          addi a2, a2, 0x64
# DIS:      <.L3>:
# DIS-NEXT:   11244: auipc a3, 0x1
# DIS-NEXT:          addi a3, a3, 0x84
# DIS-NEXT:   1124c: jal 0x112b0 <ifunc2+0x10>
# DIS:      <.Lpcrel_hi0>:
# DIS-NEXT:   11250: auipc a4, 0xfffff
# DIS-NEXT:          addi a4, a4, -0x88
# DIS:      <.Lpcrel_hi1>:
# DIS-NEXT:   11258: auipc a5, 0xfffff
# DIS-NEXT:          addi a5, a5, -0x30
# DIS:      Disassembly of section .iplt:
# DIS:      <ifunc0>:
# DIS-NEXT:   11280: auipc t3, 0x2
# DIS-NEXT:          ld t3, 0x50(t3)
# DIS-NEXT:          jalr t1, t3
# DIS-NEXT:          nop
# DIS-NEXT:   11290: auipc t3, 0x2
# DIS-NEXT:          ld t3, 0x48(t3)
# DIS:      <ifunc2>:
# DIS-NEXT:   112a0: auipc t3, 0x2
# DIS-NEXT:          ld t3, 0x40(t3)
# DIS:        112b0: auipc t3, 0x2
# DIS-NEXT:          ld t3, 0x38(t3)

.text
.globl _start
_start:
  call func
.L0:
  auipc a0, %pcrel_hi(ifunc0)
  addi a0, a0, %pcrel_lo(.L0)
.L1:
  auipc a1, %got_pcrel_hi(ifunc1)
  addi a1, a1, %pcrel_lo(.L1)
.L2:
  auipc a2, %pcrel_hi(ifunc2)
  addi a2, a2, %pcrel_lo(.L2)
.L3:
  auipc a3, %got_pcrel_hi(ifunc2)
  addi a3, a3, %pcrel_lo(.L3)
  call ifunc3
  lla a4, __rela_iplt_start
  lla a5, __rela_iplt_end

.globl func
func:
  ret

.globl ifunc0, ifunc1, ifunc2, ifunc3
.type ifunc0, @gnu_indirect_function
.type ifunc1, @gnu_indirect_function
.type ifunc2, @gnu_indirect_function
.type ifunc3, @gnu_indirect_function
.type ifunc4, @gnu_indirect_function
ifunc0:
  ret
ifunc1:
  ret
ifunc2:
  ret
ifunc3:
  ret
ifunc4:
  ret
