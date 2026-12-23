# Asm labels across two units (c-left-3-1223)

`c.judge-test/asm-label-units` links a.c and b.c on ci and expects status 0, gcc 15.2's at -O0 and -O2 (2026-12-23, the pinned gcc,
linked with musl): an asm label is the symbol two units meet by, whatever C name each gives it (doc/c/SPEC.md, "The label is the
symbol"). One unit's shapes are test/c/run/asm-label.c's.
