// cpp-words-2-1224 (the dropped words' asml): GNU's asm label names the symbol of a variable, a function, a static one, a member
// function, a static data member, a namespace's function and a block's extern variable (g++ 15.2's and clang++ 23's values; before,
// the ordinary names, an undefined function at the call); alias("r1") on a function, a kept word, the control
extern "C" int printf(const char *, ...); typedef unsigned long ul;
extern "C" int r1() { return 1; } extern "C" int a1() __attribute__((alias("r1"))); extern int foo asm("bar_real"); int foo = 5; extern "C" int bar_real; int fn() asm("g_real"); int fn() { return 7; } extern "C" int g_real(); static int st asm("st_real") = 3; struct S { int m() asm("s_m"); static int sm asm("s_sm"); }; int S::m() { return 8; } int S::sm = 9; extern "C" int s_m(S *); extern int s_x asm("s_sm");
namespace N { int f(int) asm("n_f"); int f(int a) { return a + 1; } } extern "C" int n_f(int); int main() { extern int lo asm("bar_real"); S s; printf("%d %d %d %d %d %d %d %d\n", bar_real, g_real(), st, s_m(&s), s_x, n_f(1), lo, a1()); }
