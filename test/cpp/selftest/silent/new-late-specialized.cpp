extern "C" int printf(const char *, ...);
using sz = decltype(sizeof 0); struct P { char b[64]; }; P pool; void *operator new(sz, P *, long) { printf("L"); return pool.b; }
template <class T> struct C { void m() { new (&pool, 1) T; } }; template <> struct C<char> { void m() { new (&pool, 1) char; } int *q = new (&pool, 1) int; }; template <class T> void fs() { new (&pool, 1) T; } template <> void fs<char>() { new (&pool, 1) char; }
void before() { C<char> c; c.m(); fs<char>(); }
void *operator new(sz, P *, int) { printf("I"); return pool.b; }
int main() { before(); printf("\n"); }
