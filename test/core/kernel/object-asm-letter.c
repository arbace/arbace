/* A register variable under a letter that names another register (doc/core/SPEC.md §15.32; c2r-constraints-1230): gcc has the operand in the letter's
   register and copies; the text here names that register itself. Refused by name, so these are the C shim's; under a letter that has the variable's
   register they are Rust's. Judged against gcc's object of this file, linked with object-asm-letter.main.c. Arbace's own, EPL-1.0. */
/* c2r-shim: written register */
/* c2r-shim: given register */
/* c2r-shim: high register */
/* c2r-text: same( */
/* c2r-text: any( */
/* c2r-text: one_of( */
/* c2r-mutant: asm-letter-reg */
long written(long a) { register long x __asm__("rdx"); __asm__("leaq 1(%1), %%rax" : "=a"(x) : "D"(a)); return x; }
long given(long a) { register long x __asm__("rdx") = a; long o; __asm__("leaq 2(%%rax), %0" : "=r"(o) : "a"(x)); return o; }
long high(long a) { register long x __asm__("rsi") = a; long o; __asm__("movzbl %h1, %k0" : "=r"(o) : "Q"(x)); return o; }
long same(long a) { register long x __asm__("rdx") = a; long o; __asm__("leaq 3(%%rdx), %0" : "=r"(o) : "d"(x)); return o; }
long any(long a) { register long x __asm__("r10") = a; long o; __asm__("leaq 4(%%r10), %0" : "=r"(o) : "r"(x)); return o; }
long one_of(long a) { register long x __asm__("rcx") = a; long o; __asm__("movzbl %h1, %k0" : "=Q"(o) : "Q"(x)); return o; }
