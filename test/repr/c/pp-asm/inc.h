#ifndef INC_H
#define INC_H
#ifdef __ASSEMBLER__
#define ENTRY(name) .globl name; .balign 16, 0x90; name:
#define ENTRY_AT(n) WORD+n
#else
typedef int word;
#endif
#ifdef __STDC_VERSION__
#error "a C unit"
#endif
#define WORD 0x1e
#endif
