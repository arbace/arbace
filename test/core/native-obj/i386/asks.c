/* nobj-opts-i386: -m16 -march=i386 -mregparm=3 -Os
   nobj-mutant-i386: i386-clobber
   nobj-mutant-i386: i386-cc
   nobj-mutant-i386: i386-goto
   Asm statements for i386 (k16-1227): values in named registers, one of several, in memory by its address or by a symbol, flags, clobbers, bytes. Own code. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
u32 grown (u32 lo, u32 hi, u32 by, u32 *rest) { u32 q, r; __asm__ ("subl %4, %0\n\txchgl %0, %1\n\tleal 3(%0,%1,2), %0" : "=a" (q), "=d" (r) : "0" (lo), "1" (hi), "rm" (by)); *rest = r; return q; }
int misses (int a, int b, int n) { _Bool off; __asm__ volatile ("leal 1(%1,%2,4), %1\n\tnegl %2\n\tcmpl %3, %1" : "=@ccnz" (off), "+D" (a), "+S" (b), "+c" (n) : : "memory"); return off ? b : 100; }
void stripes (void *p, int c, int n) { __asm__ volatile ("7:\tmovb %b2, (%0)\n\tincb %b2\n\taddl $3, %0\n\tdecl %1\n\tjnz 7b" : "+D" (p), "+c" (n) : "a" ((u8) c) : "memory"); }
u32 stock[4]; void mirror (int n) { __asm__ ("negl %0\n\taddl %1, %0" : "+m" (stock[1]) : "Ir" (n)); }
int short_of (int n) { _Bool v; __asm__ ("cmpl %2, %1" : "=@ccc" (v) : "m" (stock[1]), "Ir" (n)); return v; }
int short_of_two (void) { return short_of (2) * 2 + short_of (30); }
int clobbered (int a, int b, int c) { int t = a * b, u = b + c; __asm__ volatile ("xorl %%ebx, %%ebx\n\txorl %%ecx, %%ecx\n\txorl %%esi, %%esi" : : : "ebx", "ecx", "esi", "memory"); return t + u * a + c; }
u16 year (void) { u16 y; __asm__ ("movw $2027, %0" : "=rm" (y)); return y; }
int among (int v) { int n = 3; __asm__ volatile ("addl %1, %0" : "+c" (n) : "bdS" (v)); return n; }
u8 low (int v) { u8 r; __asm__ ("movb %b1, %0" : "=q" (r) : "r" (v)); return r; }
u32 cell; void lacking (int v) { __asm__ volatile ("notl %0\n\tandl %1, %0" : "+m" (cell) : "ri" (v)); __asm__ volatile ("notl %0\n\tandl %1, %0" : "+m" (cell) : "ri" (0x7f5)); }
int bytes_of (int v) { u8 a, b; __asm__ ("movb %b2, %0\n\tmovb %h2, %1" : "=&q" (a), "=&q" (b) : "Q" (v)); return a * 2 + b; }
u32 around_it (u32 v) { u32 w; __asm__ volatile ("pushl %1\n\tpopl %0" : "=r" (w) : "r" (v)); return w + v; }
int ways (int v) { int o; asm goto ("movl %1, %0\n\taddl $1, %0\n\tjs %l2\n\tjz %l3" : "=r" (o) : "r" (v) : "cc" : less, none); return o; less: return -o; none: return 1000 + o; }
int idle (int v) { asm goto ("testl %0, %0\n\tjnz %l1" : : "r" (v) : : on); return 0; on: return v * 2; }
