/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: what is no place, a register's address, a constant object, void and _Atomic (C23 6.3.2.1, 6.5.3.3, 6.5.3.4, 6.5.4.2, 6.5.17.2, 6.7.2). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
struct T { int a; int v[2]; }; struct T s, t, h(void); struct N { struct T t; } hn(void); void gv(void); int g(int, ...); extern int gi;
void a1(void) { h().a = 1; } /* { dg-error "lvalue required as left operand of assignment" } */
int *a2(void) { return &h().a; } /* { dg-error "lvalue required as unary .&. operand" } */
void a3(void) { (s = t).a = 2; } /* { dg-error "lvalue required as left operand of assignment" } */
void a4(void) { h().a++; } /* { dg-error "lvalue required as increment operand" } */
void a8(void) { hn().t.a = 1; } /* { dg-error "lvalue required as left operand of assignment" } */
int a5(void) { h().v[0] = 1; int *p = h().v; return h().a + *p; }
int a6(int c) { return __builtin_choose_expr(1, s, t).a = 1; }
void a7(struct T *p) { ({ s; }).a = 1; ({ &s; })->a = 3; (*p).a = 4; (p + 1)->v[1] = 5; (struct T){1}.a = 2; }
int *b1(void) { register int r; return &r; } /* { dg-error "address of register variable .r. requested" } */
int b2(void) { register int a[3]; return *a; } /* { dg-error "address of register variable .a. requested" } */
int b3(void) { register int a[3]; int *p = a; return *p; } /* { dg-error "address of register variable .a. requested" } */
int *b4(void) { register struct T a; return &a.a; } /* { dg-error "address of register variable .a. requested" } */
int *b5(register int r) { return &r; } /* { dg-error "address of register variable .r. requested" } */
void b6(void) { register struct T s; register int *p = &gi, r asm("rax") = 1; s.v[1] = *p; int *q = &p[1]; register struct T *u = &t; q = &u->a; q = u->v; asm("" : "+r"(r)); }
constexpr int c1 = 1; void c2(void) { c1 = 2; } /* { dg-error "read-only" } */
constexpr struct T c3 = {1}; void c4(void) { c3.a = 2; } /* { dg-error "read-only" } */
int c5(void) { auto y = c1; y = 2; const int *p = &c1; static_assert(_Generic(&c1, const int *: 1, default: 0)); return y + *p; }
int d1(void) { return g(1, gv()); } /* { dg-error "invalid use of void expression" } */
void e1(_Atomic int *p, int *q) { p = q; } /* { dg-error "incompatible pointer type" } */
void e2(_Atomic int *p, void *v, const _Atomic int *q) { p = v; v = p; q = p; int i = *p; *p = i; *p += 2; }
int f1(int *p) { return p <= nullptr || nullptr > p; }
