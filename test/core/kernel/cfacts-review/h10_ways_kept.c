struct b { int *p; struct { int *r[3]; } in; };
static struct b mk(int *p) { return (struct b){p}; }
static int f_arr(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_arr(void) { int x = 1; int *q[2] = {0, &x}; return f_arr(&x, &q[1]); }
static int f_nest(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_nest(void) { int x = 1; struct b v = {.in = {.r = {[1 ... 2] = &x}}}; return f_nest(&x, &v.in.r[2]); }
static int f_clit(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_clit(void) { int x = 1; struct b v = (struct b){&x}; return f_clit(&x, &v.p); }
static int f_forin(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_forin(void) { int x = 1; for (int *q = &x, i = 0; i < 1; i++) return f_forin(&x, &q); return 0; }
static int f_cond(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_cond(void) { int x = 1, c = 1; int *q = c ? &x : 0; return f_cond(&x, &q); }
static int f_autot(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_autot(void) { int x = 1; auto q = &x; __auto_type r = q; return f_autot(&x, &r); }
static int f_stex(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_stex(void) { int x = 1; struct b v = ({ int z; (struct b){&x}; }); return f_stex(&x, &v.p); }
static int f_stex2(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_stex2(void) { int x = 1; int *q = ({ int z = 1; if (z) z = 2; &x; }); return f_stex2(&x, &q); }
static int f_desig(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_desig(void) { int x = 1; struct b v[1] = {{{}}}; v[0] = (struct b){.in.r[1] = &x}; return f_desig(&x, &v->in.r[1]); }
static int f_unio(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_unio(void) { int x = 1; union { int *p; long l; } u = {&x}; return f_unio(&x, &u.p); }
static int f_inasg(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_inasg(void) { int x = 1; int *q, *r; r = q = &x; return f_inasg(&x, &r); }
static int f_comma(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_comma(void) { int x = 1; int *q = (0, &x); return f_comma(&x, &q); }
static int f_elvis(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_elvis(void) { int x = 1; int *q = &x ?: 0; return f_elvis(&x, &q); }
static int f_gen(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_gen(void) { int x = 1; int *q = _Generic(1, int: &x, default: 0); return f_gen(&x, &q); }
static int f_choose(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_choose(void) { int x = 1; int *q = __builtin_choose_expr(1, &x, 0); return f_choose(&x, &q); }
static int f_expect(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_expect(void) { int x = 1; int *q = (int *)__builtin_expect((long)&x, 0); return f_expect(&x, &q); }
static int f_arrd(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_arrd(void) { int x[2] = {1}; int (*q)[2] = &x; int *r = *q; return f_arrd(x, &r); }
static int f_arrd2(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_arrd2(void) { int x[2] = {1}; int *r = x; return f_arrd2(&x[0], &r); }
static int f_aset(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_aset(void) { int x = 1; int *r[2]; r[1] = &x; return f_aset(&x, &r[1]); }
static int f_memb(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_memb(void) { struct { int a[2]; int b; } s = {{1}}; int *r = &s.b - 0; r = s.a; return f_memb(&s.a[0], &r); }
static int f_typeofv(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_typeofv(void) { int x = 1; __typeof__(&x) q = &x; return f_typeofv(&x, &q); }
static int f_atom(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_atom(void) { int x = 1; int *_Atomic q = &x; int *r = q; return f_atom(&x, &r); }
static int f_swi(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_swi(void) { int x = 1; int *q; switch (1) { case 1: q = &x; } return f_swi(&x, &q); }
static int f_retst(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_retst(void) { int x = 1; struct b v = mk(&x); return f_retst(&x, &v.p); }
static int f_strst(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_strst(void) { int x = 1; struct b v; *&v.p = &x; return f_strst(&x, &v.p); }
static int f_cmpx(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_cmpx(void) { int x = 1; int *q; if ((q = &x) != 0) return f_cmpx(&x, &q); return 0; }
static int f_whil(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_whil(void) { int x = 1; int *q; while ((q = &x)) return f_whil(&x, &q); return 0; }
static int f_incs(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_incs(void) { int x[2] = {1}; int *q = x; q += 1; q--; return f_incs(x, &q); }
static int f_constc(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_constc(void) { int x = 1; const int *q = &x; int *r = (int *)q; return f_constc(&x, &r); }
static int f_ptrv(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_ptrv(void) { int x = 1; void *v = &x; int *q = v; return f_ptrv(&x, &q); }
static int f_mcpy(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int w_mcpy(void) { int x = 1; int *s = &x, *q; __builtin_memcpy(&q, &s, 8); return f_mcpy(&x, &q); }
int main(void) { return w_arr() != 19 || w_nest() != 19 || w_clit() != 19 || w_forin() != 19 || w_cond() != 19 || w_autot() != 19 || w_stex() != 19 || w_stex2() != 19 || w_desig() != 19 || w_unio() != 19 || w_inasg() != 19 || w_comma() != 19 || w_elvis() != 19 || w_gen() != 19 || w_choose() != 19 || w_expect() != 19 || w_arrd() != 19 || w_arrd2() != 19 || w_aset() != 19 || w_memb() != 19 || w_typeofv() != 19 || w_atom() != 19 || w_swi() != 19 || w_retst() != 19 || w_strst() != 19 || w_cmpx() != 19 || w_whil() != 19 || w_incs() != 19 || w_constc() != 19 || w_ptrv() != 19 || w_mcpy() != 19; }
