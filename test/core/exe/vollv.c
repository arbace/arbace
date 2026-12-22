/* c-volatile-1222 (doc/core/SPEC.md §12.11): each way C reads and writes a volatile object, a function each, its name the accesses it
   makes, counted by hand from the source: L loads, S stores, C copies of a whole object, Z zeroings, then a digit; a part (a bit-field, an
   element, a member) of a volatile object its own access, sizeof, typeof and an address none. native-exe-sample builds it and
   counts the marked nodes. It is not run. */
typedef int v4 __attribute__((vector_size(16)));
struct in { int p, q; }; struct bf { unsigned x : 5, y : 11; volatile unsigned z : 3; };
struct s { char c; volatile int m; volatile int a[3]; struct in n; struct in *np; volatile struct in *vnp; int plain; };
volatile int g; volatile struct s vs; struct s ps; struct s *pp; volatile struct s *vpp; volatile int arr[4]; volatile int mat[2][3]; volatile struct bf vb; struct bf pb;
volatile double vd; volatile float vf; volatile long double vl; volatile _Bool vbo; volatile _Complex double vz; _Complex double pz; volatile v4 vv; v4 pv; volatile union { int i; float f; } vu; int *volatile vp; volatile int *pv1; volatile __int128 vw; volatile _BitInt(100) vbi; struct in pin; volatile struct in vin; volatile enum { A, B } ve; volatile _Float16 vh;
int L1_name(void) { return g; }
int S1_name(void) { g = 1; return 0; }
int L1_paren(void) { return (g); }
int L1_deref(void) { return *pv1; }
int L1_member(void) { return ps.m; }
int L1_arrow(void) { return pp->m; }
int L1_vmember(void) { return vs.plain; }
int L1_varrow(void) { return vpp->plain; }
int L1_nested(void) { return vs.n.q; }
int L1_varrow_nested(void) { return vpp->n.q; }
int L1_viaptr(void) { return vs.np->q; }
int L2_viavptr(void) { return vs.vnp->q; }
int L1_viavptr(void) { return ps.vnp->q; }
int L1_elem(int i) { return arr[i]; }
int L1_elem2(int i) { return mat[1][i]; }
int L1_revidx(int i) { return i[arr]; }
int L1_memarr(int i) { return pp->a[i]; }
int L1_vecelem(int i) { return vv[i]; }
int S1_vecelem(int i) { vv[i] = 3; return 0; }
int S1_elem(int i) { arr[i] = 3; return 0; }
int S1_elem2(int i) { mat[i][2] = 3; return 0; }
int S1_ptridx(int i) { pv1[i] = 3; return 0; }
int S1_cond(int c) { *(c ? &g : &arr[1]) = 2; return 0; }
int L1_condsel(int c) { return c ? g : 1; }
int L1_condptr(int c, int *p) { return *(c ? p : pv1); }
int L1_cast(int *p) { return *(volatile int *) p; }
int S1_castagg(void *p) { ((volatile struct in *) p)->q = 1; return 0; }
int L1S1_add(void) { return g += 2; }
int L1S1_inc(void) { return g++; }
int L1S1_dec(void) { return --g; }
int L1S1_ptr(void) { return *vp++; }
int S2_chain(void) { return g = arr[0] = 3; }
int L1S1_chain(void) { return g = ps.m; }
int L1_bf(void) { return vb.x; }
int S1_bf(void) { vb.y = 3; return 0; }
int L1S1_bf(void) { return vb.y++; }
int L1_bfm(void) { return pb.z; }
int S1_bfm(void) { pb.z = 1; return 0; }
int L0_bfp(void) { return pb.x; }
double L1_double(void) { return vd; }
int L2S1_double(void) { vd = vd * vf; return 0; }
int L1S1_float(void) { vf++; return 0; }
int L1S1_ld(void) { vl = vl + 1; return 0; }
int L1S1_bool(void) { vbo = !vbo; return 0; }
int L1S1_i128(void) { vw += 1; return 0; }
int L1S1_bitint(void) { vbi++; return 0; }
int L1S1_enum(void) { ve = ve + 1; return 0; }
int L1S1_f16(void) { vh = vh + 1; return 0; }
int L1_union(void) { return vu.i; }
int S1_union(void) { vu.f = 1; return 0; }
int C1_rd(void) { pin = vin; return 0; }
int C1_wr(void) { vin = pin; return 0; }
int C1_rw(void) { vin = vs.n; return 0; }
int C1_arg(void) { extern int take(struct in); return take(vin); }
struct in C1_ret(void) { return vin; }
int C1_init(void) { struct in x = vin; return x.p; }
int C1_stmt(void) { vin; return 0; }
int C1_void(void) { (void) vin; return 0; }
int C1_condagg(int c) { pin = c ? vin : pin; return 0; }
int C1_stmtexpr(void) { pin = ({ vin; }); return 0; }
int C1_vec(void) { pv = vv; return 0; }
int C1_vecw(void) { vv = pv; return 0; }
int C1_vecop(void) { pv = vv + pv; return 0; }
int C1_complex(void) { pz = vz; return 0; }
int C1_complexw(void) { vz = pz; return 0; }
int C1_complexop(void) { pz = vz * pz; return 0; }
int C2_complexadd(void) { vz += pz; return 0; }
double L1_real(void) { return __real__ vz; }
int S1_imag(void) { __imag__ vz = 1; return 0; }
int S1L1_local(void) { volatile int x = 1; return x; }
int S2_local(void) { volatile int x = 1; x = 2; return 0; }
int S1L2_loop(void) { volatile int x = 1; while (x) return x; return 0; }
int L2_param(volatile int x) { return x + x; }
int L1S2_plocal(void) { volatile int x = 0; volatile int *p = &x; *p = 1; return x; }
int Z1S2L1_arr(void) { volatile int a[2] = { 1, 2 }; return a[1]; }
int Z1S1L1_struct(void) { volatile struct in x = { .q = 1 }; return x.p; }
int Z1C1L1_str(void) { volatile char x[] = "abc"; return x[1]; }
int S1L1_dbl(void) { volatile double x = 1; return x; }
int S1L1_static(void) { static volatile int x; x = 1; return x; }
int S1L1_fptr(void) { int (*volatile f)(void) = L1_name; return f(); }
int L2_unused(void) { g; g; return 0; }
int L1_voidc(void) { (void) g; return 0; }
int L1_mul0(void) { return g * 0; }
int L1_comma(void) { return (g, 1); }
int L0_sizeof(void) { return sizeof g + sizeof g++ + _Alignof(g); }
int L0_addr(void) { return &g == &arr[0] && &vs.m == pv1; }
int L0_typeof(void) { typeof(g) *p = &g; return p == 0; }
int L1_typeofun(void) { typeof_unqual(g) x = g; return x + x; }
int L1_switch(void) { switch (g) { case 1: return 1; } return 0; }
int L1_generic(void) { return _Generic(g, int: g, default: 0); }
int L1_auto(void) { __auto_type x = g; return x + x; }
int L1_builtin(void) { return __builtin_expect(g, 0); }
typedef volatile int vi; union tu { vi x; long l; } tu; union tv { struct { vi y; } s; long l; } tv; struct ts { char c; vi m; int plain; } ts[2]; long sink; void use(int);
int L5S5_union(union tu *p, int v) { p->x = v; tu.x = v; tu.x += 2; p->x++; tv.s.y = v; return p->x + tu.x + tv.s.y; }
int L2S5_literal(int v) { vi *p = &(vi){ 1 }; *p = v; (vi){ 2 } = v; return *p + (vi){ 3 }; }
int L3S4_addrderef(int v) { *&g = v; *&arr[1] = v; (*&arr)[2] = v; *&*&g += 1; return *&g + (*&arr)[2]; }
int L4_comma(int v) { int x = (0, g); x += (v, arr[1]); (v, g) ? use(1) : use(2); return x + (0, g); }
int L2S2_vla(int n, int v) { vi l[n][n]; l[1][1] = v; vi (*q)[n] = l; q[0][1] = v; return l[1][1] + q[0][1]; }
int L1S1_vlaptr(int n, vi (*p)[n], int v) { p[1][0] = v; return p[1][0]; }
int L6_reads(int v) { int x = g; long y = g; if (g) x++; switch (g) { case 1: x++; } while (g > v) x++; use(g); return x + y; }
int L6_operands(int v) { sink = -g + !g + (g && v) + (long) g + __builtin_expect(g, 0); return ({ g; }); }
int L3S2_incdec(vi *p) { ++*p; (*p)--; return *p; }
int L2S2_arrmember(int i, int v) { ts[i].m = v; (&ts[i])->m += v; return ts[i].m; }
struct an { volatile struct { int f; unsigned b : 2; int e[2]; struct { int deep; }; }; volatile union { int u; float w; }; int z; } an;
struct ch { struct ch *volatile next; struct ch *plain; volatile struct ch *v; int x; } *ch;
int L6S6_anon(struct an *p, int v) { p->f = v; an.f = v; p->u = v; an.e[1] = v; an.deep = v; (&an)->w = v; return p->f + an.f + p->u + p->e[v] + p->deep + (int) p->w; }
int L1S1_anonbit(struct an *p) { p->b = 1; return p->b; }
int L0S0_anonplain(struct an *p, int v) { p->z = v; return an.z; }
int L5_chain(struct ch *p) { return p->next->next->x + p->plain->next->x + p->v->plain->x + p->plain->v->x; }
int S3_overflow(int a) { return __builtin_add_overflow(a, 1, &g) + __builtin_mul_overflow(a, 2, pv1) + __builtin_ssub_overflow(a, 3, &an.f); }
int S2_overflowwide(int a) { return __builtin_add_overflow(a, 1, &vw) + __builtin_mul_overflow(a, 2, &vbi); }
int L2_overflowarg(void) { int r; return __builtin_add_overflow(g, arr[1], &r) + __builtin_add_overflow_p(1, 2, r); }
int main(void) { return 0; }
