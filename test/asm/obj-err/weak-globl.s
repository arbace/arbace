# queue 831's fix round (H1): `.globl` on a symbol bound weak before is an error in LLVM's ELF streamer (MCELFStreamer's
# emitSymbolAttribute, MCSA_Global: llvm-project 23.1.5, llvm/lib/MC/MCELFStreamer.cpp:168-177), reported at the
# statement's start (getStartTokLoc), where GNU as keeps the symbol weak. The expected diagnostics, weak-globl.err, are
# derived by hand from LLVM 23.1.5's rules, not recorded.
.weak hook
.globl hook
hook:
ret
