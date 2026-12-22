/* c-volatile-1222: an expression statement that names a volatile struct, union or complex object reads it (C23 6.3.2.1p2, 5.1.2.4), as
   gcc 15.2 does: ci gave its address alone and read nothing. The pointer is null, so a read is a SIGSEGV, which the handler leaves
   by siglongjmp. F's lines are the places such a statement can stand. R's are the shapes: gcc reads a record or an array of 1, 2, 4,
   8 or 16 bytes, or of one member it has a machine mode for, and drops the read of any other (its BLKmode), as this does.
   Status 0 when ci agrees with gcc 15.2 (x86-64, -O0 and -O2, 2026-12-22), else the first check that failed. */
#include <setjmp.h>
#include <signal.h>
static sigjmp_buf jb;
static int n, fails;
static void on (int s) { siglongjmp (jb, 1); }
#define F(want, ...) do { volatile int read = 0; n++; if (sigsetjmp (jb, 1) == 0) { __VA_ARGS__; } else read = 1; if (read != want && !fails) fails = n; } while (0)
#define R(want, ...) { volatile __VA_ARGS__ *volatile p = 0; F (want, *p); }

struct s { int a, b; };
static struct s own = { 1, 2 };
static volatile struct s vs = { 3, 4 };

static void places (void)
{
  volatile struct s *volatile p = 0;
  struct s *volatile q = 0;
  volatile _Complex double *volatile z = 0;
  _Complex double *volatile y = 0;
  volatile struct { int f : 3; char c[9]; } *volatile f = 0;
  int c = 1;
  F (1, *p);
  F (1, (void) *p);
  F (1, (*p, c));
  F (1, (c, *p));
  F (1, (void) (c, *p));
  F (1, c ? *p : vs);
  F (0, c ? vs : *p);
  F (1, (void) (c ? *p : vs));
  F (1, ({ *p; }));
  F (1, *(volatile struct s *) q);
  F (1, p[2]);
  F (1, for (*p; 0;) ;);
  F (1, for (int i = 0; i < 1; i++, *p) ;);
  F (1, *z);
  F (1, (void) *z);
  F (1, p->b);
  F (1, f->f);
  F (1, f->c[1]);
  F (1, own = *p);
  F (0, *q);
  F (0, *y);
  F (0, &*p);
  F (0, f->c);
  F (0, sizeof *p);
  F (0, vs);
}

static void shapes (void)
{
  R(1, struct{char a;});
  R(1, struct{char a,b;});
  R(0, struct{char a,b,c;});
  R(1, struct{short a;int b;});
  R(0, struct{int a,b,c;});
  R(1, struct{long a,b;});
  R(0, struct{long a,b,c;});
  R(0, struct{char a[3];});
  R(1, struct{char a[4];});
  R(0, struct{char a[9];});
  R(1, struct{char a[16];});
  R(0, struct{char a[3],b;});
  R(1, struct{int a[2];long b;});
  R(0, struct{int a[3];int b;});
  R(1, struct{long double a;});
  R(1, struct{double a;});
  R(1, struct{double a,b;});
  R(1, struct{double a;float b;});
  R(1, struct{float a;});
  R(1, struct{_Complex double a;});
  R(1, struct{_Complex float a;int b,c;});
  R(0, struct{long double a,b;});
  R(1, struct{_Complex long double a;});
  R(0, struct{});
  R(0, struct{struct{char a,b,c;}x;char d;});
  R(1, struct{struct{int a,b;}x;long d;});
  R(1, struct{struct{long a,b;}x;});
  R(0, struct{struct{long a,b,c;}x;});
  R(1, union{int a;char c[4];});
  R(0, union{int a;char c[3];});
  R(0, union{int a;char c[9];});
  R(1, union{int a;double d;});
  R(0, union{long double a;int b;});
  R(1, union{struct{long a,b;}x;long d;});
  R(1, struct{int a:3;int b:7;});
  R(1, struct{int a:3;long b:40;char c;});
  R(0, struct __attribute__((packed)){char a;int b;});
  R(1, struct __attribute__((packed)){char a;short b;char c;});
  R(1, struct __attribute__((packed)){int a;long b;int c;});
  R(1, struct{__int128 a;});
  R(0, struct{int n;int f[];});
  R(1, struct{int n;int f[0];});
  R(0, struct{int f[0];});
  R(1, struct{long double a;char b[0];});
  R(1, _Complex float);
  R(1, _Complex long double);
  R(1, _Complex int);
  R(1, struct{float a[2];});
  R(1, struct{float a[1];});
  R(1, struct{struct{} e;int a;});
  R(1, struct{int a; struct{} e;});
  R(1, struct{char a[1];});
  R(1, struct{char a[2][2];});
  R(0, struct{char a[3][1];});
  R(1, struct{long double a[1];});
  R(0, struct{long double a[2];});
  R(0, struct{int a; long double b;});
  R(0, union{char c[3]; char d[4];});
  R(1, union{float a;});
  R(1, union{float a;int b;});
  R(0, union{long double a;});
  R(0, union{long double a; __int128 b;});
  R(1, struct __attribute__((aligned(8))){int a;});
  R(0, struct __attribute__((aligned(16))){char a[9];});
  R(1, union __attribute__((transparent_union)){int a;});
  R(0, union{_Complex long double a;});
  R(0, union{struct{long double a;}x;});
  R(0, union{struct{_Complex long double a;}x;});
  R(0, union{long double a;_Complex long double b;});
  R(1, union{_Complex double a;});
  R(0, struct{_BitInt(200) a;});
  R(1, _BitInt(100));
  R(1, struct{_BitInt(100) a;});
  R(0, struct{_BitInt(128) a;int b;});
  R(1, _Float128);
  R(1, union{_Float128 a;int b;});
  R(1, union{int a[2];struct{int x:3,:5;}b;});
  R(0, struct{int:0;});
  R(0, struct{int:5;});
  R(0, struct{int f[];});
  R(1, struct{int a;union{};});
  R(1, union{int a;struct{long double a[0];}b;});
  { typedef int V __attribute__((vector_size(8))); R(1, V); }
  { typedef int V __attribute__((vector_size(16))); R(1, V); }
  { typedef int V __attribute__((vector_size(32))); R(0, V); }
  { typedef float V __attribute__((vector_size(4))); R(0, V); }
  R(0, struct{int a __attribute__((vector_size(32)));});
  R(0, struct{int a __attribute__((vector_size(16)));int b;});
  R(0, union{int a __attribute__((vector_size(32)));int b[8];});
  R(1, union{int a __attribute__((vector_size(16)));int b[4];});
}

int main (void)
{
  signal (SIGSEGV, on);
  places ();
  shapes ();
  return fails;
}
