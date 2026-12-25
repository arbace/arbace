# gcc-made riscv64 executables, kept as bytes (riscv-gcc-1225)

Fixtures of the core's reading of switch tables that gcc writes and our own assembler never does (a linked file of gas's keeps no
`.L` names: its relocations against local labels go by section symbols). Built 2026-12-25 on main's host by the pinned
riscv-none-elf toolchain, gcc 16.2.0 (Alpine Linux) and GNU ld (GNU Binutils) 2.45.1 (`-lgcc`, none of whose code these call):

    riscv-none-elf-gcc -march=rv64gc -mabi=lp64d -mcmodel=MODEL -OPT -ffreestanding -static -nostdlib -nostartfiles \
      -o switch-jump.rv64gc.OPT.MODEL switch-jump.c -lgcc        # -OPT: -O2, or -Os

- `switch-jump.c`, `rt.h`: the sources (rt.h gives `_start`, write and exit by ecall, memcpy and its kin; no libc).
- `switch-jump.rv64gc.O2.medlow`: medlow's tables, `.word .L19` absolute, their address made by c.lui and an addi that other
  instructions part from it; `switch-jump.rv64gc.O2.medlow.s`, gcc's own assembly of it (`-S`, the same flags).
- `switch-jump.rv64gc.O2.medany`: medany's, `.word .L - .Ltab` from an address auipc and addi make.
- `switch-jump.rv64gc.Os.medlow`: -Os under medlow, the dispatch's c.lui in the prologue and its addi fifteen instructions on.

The rows that run them are `mach-riscv64-gcc-medlow.s`, `mach-riscv64-gcc-medlow-os.s` and `mach-riscv64-gcc-medany.s` (`# linked:` with each file's sha256).
The source is this repository's own (riscv-gcc-1225).
