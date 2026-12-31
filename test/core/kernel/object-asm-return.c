/* Carriage returns in an asm text (doc/core/SPEC.md §15.32): beside a line's end they are nothing, to gas and to LLVM's assembler. One within a line is a blank to the first alone, and stays the C shim's, as
   every other control character does, in a comment too. So does a text with a directive that gas alone knows, `.sect`. A clerk's typewriter. Judged against gcc's object of this file, linked with object-asm-return.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: core::arch::asm!("incq typed(%rip)", options( */
/* c2r-text: "shlq $3, {o0:r}", "addq $5, {o0:r}" */
/* c2r-in-c: function split, function carriage, function bell, function wide, function ribbon */
/* c2r-shim: split text */
/* c2r-shim: carriage text */
/* c2r-shim: bell text */
/* c2r-shim: wide text */
/* c2r-shim: ribbon text */
/* c2r-mutant: asm-return-any */
/* c2r-mutant: asm-directive-any */
typedef unsigned long u64;
__attribute__((used)) u64 typed;

/* no operand; the lines ended the wrong way round */
void key(void) { __asm__ __volatile__("incq typed(%rip)\n\r"); }
u64 lines(u64 v) { __asm__("shlq $3, %0\r\n\t\n\raddq $5, %0\r\r\n" : "+r"(v) : : "cc"); return v; }
/* within a line: a blank between two operands */
u64 split(void) { u64 v; __asm__("movq $41,\r%0" : "=r"(v)); return v; }
void carriage(u64 v) { __asm__ __volatile__("movq %0,\rtyped(%%rip)" : : "r"(v) : "memory"); }
/* beside a line's end, but behind one mark of a string: refused, whatever the mark is */
u64 wide(void) { u64 v; __asm__("movq $9, %0 # 5\" wide\n\r" : "=r"(v)); return v; }
/* a bell in a comment, which both assemblers pass over */
u64 bell(void) { u64 v; __asm__("movq $7, %0 # ding \a" : "=r"(v)); return v; }
/* a directive that LLVM's assembler has no word for */
void ribbon(void) { __asm__ __volatile__(".pushsection .ribbon, \"a\"\n\t.sect .ribbon, \"a\"\n\t.byte 7\n\t.popsection"); }
