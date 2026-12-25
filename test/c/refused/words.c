/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-words-1224: words gcc 15.2 refuses and ci took without a word (adfca's programs mode-ptr, mode-ret, mode-array,
   open-asm-label, open-asm-input, open-extern-vla and open-align-param, gcc's answers): a mode on a pointer, a function and an
   array; an asm goto's label named as an operand; an input's matching constraint naming another input; an extern array in a
   block whose size is a comma's, no constant expression; aligned on a parameter. Their mutant: CI_WORDS_MUTANT=refusals. */
typedef int *p32 __attribute__ ((mode (SI))); /* { dg-error "invalid pointer mode .SI." } */
int __attribute__ ((mode (QI))) g (void); /* { dg-error "mode .QI. applied to inappropriate type" } */
int a3[3] __attribute__ ((mode (QI))); /* { dg-error "mode .QI. applied to inappropriate type" } */
void f1 (void) { int a = 1; asm goto ("" : : [l] "r" (a) : : l); l: ; } /* { dg-error "duplicate .asm. operand name .l." } */
void f2 (void) { int a = 1, b = 2; asm ("" : [r] "=r" (a) : [s] "[r]" (b), "[s]" (b)); } /* { dg-error "matching constraint references invalid operand number" } */
void f3 (void) { extern int ea[(1, 2)]; } /* { dg-error "object with variably modified type must have no linkage" } */
int f4 (int a __attribute__ ((aligned (16)))) { return a; } /* { dg-error "alignment may not be specified for .a." } */
/* the lines gcc takes: a pointer's own mode, a parameter's unused, a block's array of a comma's size */
int *p64 __attribute__ ((mode (DI)));
int f5 (int x __attribute__ ((unused)), char b) { return x + b; }
int f6 (void) { int va[(1, 2)]; return sizeof va; }
