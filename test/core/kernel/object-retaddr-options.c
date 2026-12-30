/* What a unit's options ask of every function's entry and return, in the naked wrappers of doc/core/SPEC.md §15.36, which no option of
   rustc's reaches: `endbr64` first, the kernel's return thunk where the wrapper returns. A wrapper that jumps, one that calls, one whose
   arguments take all six registers. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-retaddr-options.main.c, whose thunk counts. Arbace's own, EPL-1.0. */
/* c2r-flags: -fcf-protection=none -fcf-protection=branch -mfunction-return=thunk-extern */
/* c2r-text: "endbr64", "mov rsi, qword ptr [rsp]", "jmp {body}" */
/* c2r-text: "jmp __x86_return_thunk" */
/* c2r-no-text: "ret" */
/* c2r-mutant: ra-options */
void *caller(int a) { return a ? __builtin_return_address(0) : (void *)0; }
void *frame(int a) { return a ? __builtin_frame_address(0) : (void *)0; }
long six(long a, long b, long c, long d, long e, long f) { return __builtin_return_address(0) ? a + b + c + d + e + f : 0; }
