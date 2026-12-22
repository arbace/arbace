# queue 831's fix round (H1): `.globl` on a symbol bound local before, the same error as weak-globl.s's ("Note, we also
# disallow changed binding from .local": llvm-project 23.1.5, llvm/lib/MC/MCELFStreamer.cpp:168-177). The expected
# diagnostics, local-globl.err, are derived by hand from LLVM 23.1.5's rules, not recorded.
.local f
.globl f
f:
ret
