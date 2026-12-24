/* What nothing uses (cgo-unused-1224): an object, a value, a label, a parameter, a function that no C reads, or that only a comma's left
   side, a cast to void, a statement of its own, sizeof, dead code or a write of its own names; a function a shape. Go refuses a variable
   declared and not used: cgo had asked the C which objects are read, and what is read may leave no trace in the Go
   (`char h = d; int t = (h, 5);`); and it printed a member of a call's struct as a statement (`mk(d).a;`), which Go refuses too. The
   runs must equal ci's and gcc 15.2's. cgo's faults unread and member-stmt make each wrong again. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct S { int a; long b[3]; }; union U { int i; char c[4]; }; int gi = 3; int g(void) { gi++; return gi; } static int id(int x) { return x; }
static struct S mk(int a) { struct S s = {a}; return s; } static void vu(int n, ...) { __builtin_va_list l; __builtin_va_start(l, n); __builtin_va_end(l); }
static void cu(int *p) { printf("cu\n"); } static int never(int a, int b) { return a; } static int never2(void); int unusedg; static int unuseds = 4; static const int unusedc[] = {1, 2};
static int f_comma_int(int d, int up, struct S us) { char h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_two(int d, int up, struct S us) { int h = d, k = d; int t = (h, k, 5); printf("%d\n", t); return 0; }
static int f_comma_expr(int d, int up, struct S us) { int h = d; int t = (h + 1, 5); printf("%d\n", t); return 0; }
static int f_comma_float(int d, int up, struct S us) { double h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_ptr(int d, int up, struct S us) { int *h = &gi; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_struct(int d, int up, struct S us) { struct S h = {d}; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_member(int d, int up, struct S us) { struct S h = {d}; int t = (h.a, 5); printf("%d\n", t); return 0; }
static int f_comma_arr(int d, int up, struct S us) { int h[3] = {d}; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_elem(int d, int up, struct S us) { int h[3] = {d}; int i = d; int t = (h[i & 1], 5); printf("%d\n", t); return 0; }
static int f_comma_deref(int d, int up, struct S us) { int *h = &gi; int t = (*h, 5); printf("%d\n", t); return 0; }
static int f_comma_call(int d, int up, struct S us) { int h = d; int t = (id(h), 5); printf("%d\n", t); return 0; }
static int f_comma_wide(int d, int up, struct S us) { __int128 h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_cplx(int d, int up, struct S us) { _Complex double h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_vec(int d, int up, struct S us) { typedef int v4 __attribute__((vector_size(16))); v4 h = {d}; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_vol(int d, int up, struct S us) { volatile int h = d; int t = (h, 5); printf("%d\n", t); return 0; }
static int f_comma_void(int d, int up, struct S us) { int h = d; h, printf("x\n"); return 0; }
static int f_comma_cond(int d, int up, struct S us) { int h = d; if (h, d) printf("%d\n", d); return 0; }
static int f_comma_for(int d, int up, struct S us) { int h = d; for (int i = 0, k = 2; h, i < 2; k, i++) printf("%d\n", i); return 0; }
static int f_comma_ret(int d, int up, struct S us) { int h = d; printf("%d\n", d); return h, 7; return 0; }
static int f_comma_arg(int d, int up, struct S us) { int h = d; printf("%d\n", (h, d)); return 0; }
static int f_comma_nested(int d, int up, struct S us) { int h = d, k = d; int t = ((h, k), 5); printf("%d\n", t); return 0; }
static int f_comma_and(int d, int up, struct S us) { int h = d, k = d; int t = (h && k, 5); printf("%d\n", t); return 0; }
static int f_comma_tern(int d, int up, struct S us) { int h = d, k = d; int t = (d ? h : k, 5); printf("%d\n", t); return 0; }
static int f_comma_param(int d, int up, struct S us) { int t = (d, 5); printf("%d\n", t); return 0; }
static int f_comma_const(int d, int up, struct S us) { int t = (1, 2, d); printf("%d\n", t); return 0; }
static int f_comma_asg(int d, int up, struct S us) { int h; int t = (h = d, 5); printf("%d\n", t); return 0; }
static int f_comma_inc(int d, int up, struct S us) { int h = d; int t = (h++, 5); printf("%d\n", t); return 0; }
static int f_void_local(int d, int up, struct S us) { int h = d; (void)h; printf("%d\n", d); return 0; }
static int f_void_struct(int d, int up, struct S us) { struct S h = {d}; (void)h; printf("%d\n", d); return 0; }
static int f_void_expr(int d, int up, struct S us) { int h = d, k = d; (void)(h + k); printf("%d\n", d); return 0; }
static int f_void_ptr(int d, int up, struct S us) { char *h = "a"; (void)h; (void)*h; printf("%d\n", d); return 0; }
static int f_void_param(int d, int up, struct S us) { (void)d; printf("1\n"); return 0; }
static int f_void_tern(int d, int up, struct S us) { int h = d, k = 2; d ? (void)h : (void)k; printf("%d\n", d); return 0; }
static int f_stmt_name(int d, int up, struct S us) { int h = d; h; printf("%d\n", d); return 0; }
static int f_stmt_op(int d, int up, struct S us) { int h = d, k = d; h + k; -h; !k; h == k; h < 3 && k; printf("%d\n", d); return 0; }
static int f_stmt_cast(int d, int up, struct S us) { int h = d; (long)h; (char)h; printf("%d\n", d); return 0; }
static int f_stmt_deref(int d, int up, struct S us) { int *h = &gi; *h; h[1 - 1]; printf("%d\n", d); return 0; }
static int f_stmt_const(int d, int up, struct S us) { 5; "a"; 1.0; printf("%d\n", d); return 0; }
static int f_stmt_addr(int d, int up, struct S us) { int h = d; &h; printf("%d\n", d); return 0; }
static int f_stmt_sizeof(int d, int up, struct S us) { int h = d; sizeof h; sizeof(h + 1); printf("%d\n", d); return 0; }
static int f_stmt_div(int d, int up, struct S us) { int h = d, k = 3; h / k; h % k; h << k; printf("%d\n", d); return 0; }
static int f_decl_only(int d, int up, struct S us) { int h; printf("%d\n", d); return 0; }
static int f_decl_init(int d, int up, struct S us) { int h = d; printf("%d\n", d); return 0; }
static int f_decl_call(int d, int up, struct S us) { int h = g(); printf("%d\n", gi); return 0; }
static int f_decl_struct(int d, int up, struct S us) { struct S h; struct S k = {1}; union U u; int a[3]; int b[2] = {1}; printf("%d\n", d); return 0; }
static int f_decl_static(int d, int up, struct S us) { static int h; static int k = 3; static struct S s; printf("%d\n", d); return 0; }
static int f_decl_const(int d, int up, struct S us) { const int h = 5; enum { A, B }; typedef int T; struct L { int x; }; printf("%d\n", d); return 0; }
static int f_decl_vla(int d, int up, struct S us) { int h[d + 1]; printf("%d\n", d); return 0; }
static int f_decl_fnptr(int d, int up, struct S us) { int (*h)(void) = g; printf("%d\n", d); return 0; }
static int f_decl_float(int d, int up, struct S us) { double h = d; float k; long double l = d; printf("%d\n", d); return 0; }
static int f_decl_attr(int d, int up, struct S us) { int h __attribute__((unused)) = d; [[maybe_unused]] int k = 1; printf("%d\n", d); return 0; }
static int f_decl_extern(int d, int up, struct S us) { extern int gi2; extern int gf2(int); int gf3(void); printf("%d\n", d); return 0; }
static int f_decl_nested(int d, int up, struct S us) { int nf(int x) { return x + d; } printf("%d\n", d); return 0; }
static int f_asg_only(int d, int up, struct S us) { int h; h = d; printf("%d\n", d); return 0; }
static int f_asg_twice(int d, int up, struct S us) { int h = 1; h = d; h = 3; printf("%d\n", d); return 0; }
static int f_asg_op(int d, int up, struct S us) { int h = 1; h += d; h++; --h; h <<= 1; printf("%d\n", d); return 0; }
static int f_asg_member(int d, int up, struct S us) { struct S h; h.a = d; h.b[1] = 3; printf("%d\n", d); return 0; }
static int f_asg_elem(int d, int up, struct S us) { int h[3]; h[1] = d; printf("%d\n", d); return 0; }
static int f_asg_ptr(int d, int up, struct S us) { int *h; h = &gi; h = 0; printf("%d\n", d); return 0; }
static int f_asg_chain(int d, int up, struct S us) { int h, k; h = k = d; printf("%d\n", d); return 0; }
static int f_asg_chain2(int d, int up, struct S us) { int h, k; h = k = d; printf("%d\n", h); return 0; }
static int f_asg_struct(int d, int up, struct S us) { struct S h, k = {d}; h = k; printf("%d\n", d); return 0; }
static int f_asg_loop(int d, int up, struct S us) { int h = 0; for (int i = 0; i < 3; i++) h = i; printf("%d\n", d); return 0; }
static int f_asg_branch(int d, int up, struct S us) { int h; if (d) h = 1; else h = 2; printf("%d\n", d); return 0; }
static int f_asg_self(int d, int up, struct S us) { int h = d; h = h; printf("%d\n", d); return 0; }
static int f_asg_param(int d, int up, struct S us) { d = 4; printf("1\n"); return 0; }
static int f_asg_selfop(int d, int up, struct S us) { int h = d; h = h + 1; printf("%d\n", d); return 0; }
static int f_sizeof_only(int d, int up, struct S us) { int h; long k = 2; printf("%d\n", (int)(sizeof h + sizeof(k))); return 0; }
static int f_sizeof_init(int d, int up, struct S us) { int h = d; double k = d; printf("%d\n", (int)(sizeof h + sizeof(k + h))); return 0; }
static int f_sizeof_arr(int d, int up, struct S us) { int h[3]; struct S s; printf("%d\n", (int)(sizeof h / sizeof h[0] + sizeof s.b)); return 0; }
static int f_typeof_only(int d, int up, struct S us) { int h = d; typeof(h) k = 2; __typeof__(h + 1L) l = 3; printf("%d\n", k + (int)l); return 0; }
static int f_alignof_only(int d, int up, struct S us) { int h = d; printf("%d\n", (int)_Alignof(h)); return 0; }
static int f_generic_only(int d, int up, struct S us) { int h = d, k = 2; printf("%d\n", _Generic(h, int: 1, default: k)); return 0; }
static int f_offs_only(int d, int up, struct S us) { struct S h; printf("%d\n", (int)__builtin_offsetof(typeof(h), b)); return 0; }
static int f_types_comp(int d, int up, struct S us) { int h = d; printf("%d\n", __builtin_types_compatible_p(typeof(h), int)); return 0; }
static int f_dead_return(int d, int up, struct S us) { printf("%d\n", d); return 1; int h = d; h++; printf("no %d\n", h); return 0; }
static int f_dead_return2(int d, int up, struct S us) { int h = d; printf("%d\n", d); return 1; printf("no %d\n", h); return 0; }
static int f_dead_goto(int d, int up, struct S us) { int h = d; printf("%d\n", d); goto e; h = 2; printf("%d\n", h); e: return 3; return 0; }
static int f_dead_goto2(int d, int up, struct S us) { int h = d; goto e; { int k = h; printf("%d\n", k); } e: printf("%d\n", d); return 0; }
static int f_dead_break(int d, int up, struct S us) { int h = d; for (;;) { break; h++; printf("%d\n", h); } printf("%d\n", d); return 0; }
static int f_dead_cont(int d, int up, struct S us) { int h = d; for (int i = 0; i < 2; i++) { printf("%d\n", i); continue; h++; } return 0; }
static int f_dead_if0(int d, int up, struct S us) { int h = d; if (0) printf("%d\n", h); printf("%d\n", d); return 0; }
static int f_dead_if1(int d, int up, struct S us) { int h = d; if (1) printf("%d\n", d); else printf("%d\n", h); return 0; }
static int f_dead_while0(int d, int up, struct S us) { int h = d; while (0) printf("%d\n", h); do { printf("%d\n", d); } while (0); return 0; }
static int f_dead_for0(int d, int up, struct S us) { int h = d; for (; 0;) h++; printf("%d\n", d); return 0; }
static int f_dead_and0(int d, int up, struct S us) { int h = d; if (0 && h) printf("no\n"); if (1 || h) printf("%d\n", d); return 0; }
static int f_dead_tern(int d, int up, struct S us) { int h = d, k = 2; printf("%d\n", 1 ? k : h); return 0; }
static int f_dead_switch2(int d, int up, struct S us) { int h = d; switch (2) { case 1: printf("%d\n", h); break; case 2: printf("b\n"); } return 0; }
static int f_dead_unreach(int d, int up, struct S us) { int h = d; if (d > 100) { __builtin_unreachable(); h++; } printf("%d\n", d); return 0; }
static int f_dead_ret_label(int d, int up, struct S us) { printf("%d\n", d); return 1; int h; l: h = 2; printf("%d\n", h); goto l; return 0; }
static int f_inf_loop(int d, int up, struct S us) { int h = d; for (;;) { printf("%d\n", d); return 2; } h++; return h; return 0; }
static int f_label_unused(int d, int up, struct S us) { printf("%d\n", d); l: ; m: return 1; return 0; }
static int f_label_dead(int d, int up, struct S us) { printf("%d\n", d); if (0) goto l; return 2; l: printf("no\n"); return 0; }
static int f_label_addr(int d, int up, struct S us) { void *h = &&l; printf("%d\n", d); l: ; return 0; }
static int f_label_loop(int d, int up, struct S us) { l: for (int i = 0; i < 2; i++) { if (i) break; printf("%d\n", i); } return 0; }
static int f_sx_unused(int d, int up, struct S us) { int h = d; ({ h; }); ({ int k = h; k; }); printf("%d\n", d); return 0; }
static int f_sx_value(int d, int up, struct S us) { int t = ({ int k = d; int u = 3; k; }); printf("%d\n", t); return 0; }
static int f_sx_void(int d, int up, struct S us) { int h = d; ({ (void)h; }); (void)({ int k = 2; k + 1; }); printf("%d\n", d); return 0; }
static int f_tern_same(int d, int up, struct S us) { int h = d; d ? h : 2; printf("%d\n", d); return 0; }
static int f_and_dead_rhs(int d, int up, struct S us) { int h = d; d && h; d || h; d && (h = 2); printf("%d\n", d); return 0; }
static int f_mul0(int d, int up, struct S us) { int h = d; printf("%d\n", h * 0); return 0; }
static int f_and0(int d, int up, struct S us) { int h = d; printf("%d\n", h & 0); return 0; }
static int f_elvis(int d, int up, struct S us) { int h = d; printf("%d\n", 5 ?: h); return 0; }
static int f_loop_var(int d, int up, struct S us) { for (int i = 0, k = 5; i < 2; i++) printf("x\n"); return 0; }
static int f_loop_count(int d, int up, struct S us) { for (int i = 0; i < 2; i++) printf("x\n"); return 0; }
static int f_switch_decl(int d, int up, struct S us) { switch (d) { int h; case 3: h = 2; printf("%d\n", d); break; } return 0; }
static int f_memcpy_only(int d, int up, struct S us) { int h; memcpy(&h, &d, 4); printf("%d\n", d); return 0; }
static int f_memset_only(int d, int up, struct S us) { struct S h; memset(&h, 0, sizeof h); printf("%d\n", d); return 0; }
static int f_addr_only(int d, int up, struct S us) { int h; int *p = &h; printf("%d\n", d); return 0; }
static int f_addr_cmp(int d, int up, struct S us) { int h; printf("%d\n", &h != 0); return 0; }
static int f_ret_unused(int d, int up, struct S us) { g(); id(d); (void)g(); printf("%d\n", gi); return 0; }
static int f_ret_unused_s(int d, int up, struct S us) { mk(d); (void)mk(d); mk(d).a; mk(d).b[1]; printf("%d\n", d); return 0; }
static int f_asm_in(int d, int up, struct S us) { int h = d; __asm__("" : : "r"(h)); printf("%d\n", d); return 0; }
static int f_asm_out(int d, int up, struct S us) { int h; __asm__("" : "=r"(h)); printf("%d\n", d); return 0; }
static int f_clit(int d, int up, struct S us) { (struct S){d}; (int){d}; (int[]){d, 2}; printf("%d\n", d); return 0; }
static int f_va(int d, int up, struct S us) { printf("%d\n", d); vu(1, 2, 3); return 0; }
static int f_cleanup(int d, int up, struct S us) { int h __attribute__((cleanup(cu))) = d; printf("%d\n", d); return 0; }
static int f_reg(int d, int up, struct S us) { register int h = d; register int k; printf("%d\n", d); return 0; }
static int f_bitf(int d, int up, struct S us) { struct { int a : 3; int b : 4; } h; h.a = d; h.b; printf("%d\n", d); return 0; }
static int f_cast_drop(int d, int up, struct S us) { long h = d; (void)(char)h; (int)(h, d); printf("%d\n", d); return 0; }
static int f_auto_ty(int d, int up, struct S us) { __auto_type h = d; __auto_type k = 2.0; printf("%d\n", d); return 0; }
static int f_volatile_d(int d, int up, struct S us) { volatile int h; volatile int k = d; h = 2; k; printf("%d\n", d); return 0; }
int main(void) {
  printf("comma_int\n"); printf("r %d\n", f_comma_int(3, 4, (struct S){1}));
  printf("comma_two\n"); printf("r %d\n", f_comma_two(3, 4, (struct S){1}));
  printf("comma_expr\n"); printf("r %d\n", f_comma_expr(3, 4, (struct S){1}));
  printf("comma_float\n"); printf("r %d\n", f_comma_float(3, 4, (struct S){1}));
  printf("comma_ptr\n"); printf("r %d\n", f_comma_ptr(3, 4, (struct S){1}));
  printf("comma_struct\n"); printf("r %d\n", f_comma_struct(3, 4, (struct S){1}));
  printf("comma_member\n"); printf("r %d\n", f_comma_member(3, 4, (struct S){1}));
  printf("comma_arr\n"); printf("r %d\n", f_comma_arr(3, 4, (struct S){1}));
  printf("comma_elem\n"); printf("r %d\n", f_comma_elem(3, 4, (struct S){1}));
  printf("comma_deref\n"); printf("r %d\n", f_comma_deref(3, 4, (struct S){1}));
  printf("comma_call\n"); printf("r %d\n", f_comma_call(3, 4, (struct S){1}));
  printf("comma_wide\n"); printf("r %d\n", f_comma_wide(3, 4, (struct S){1}));
  printf("comma_cplx\n"); printf("r %d\n", f_comma_cplx(3, 4, (struct S){1}));
  printf("comma_vec\n"); printf("r %d\n", f_comma_vec(3, 4, (struct S){1}));
  printf("comma_vol\n"); printf("r %d\n", f_comma_vol(3, 4, (struct S){1}));
  printf("comma_void\n"); printf("r %d\n", f_comma_void(3, 4, (struct S){1}));
  printf("comma_cond\n"); printf("r %d\n", f_comma_cond(3, 4, (struct S){1}));
  printf("comma_for\n"); printf("r %d\n", f_comma_for(3, 4, (struct S){1}));
  printf("comma_ret\n"); printf("r %d\n", f_comma_ret(3, 4, (struct S){1}));
  printf("comma_arg\n"); printf("r %d\n", f_comma_arg(3, 4, (struct S){1}));
  printf("comma_nested\n"); printf("r %d\n", f_comma_nested(3, 4, (struct S){1}));
  printf("comma_and\n"); printf("r %d\n", f_comma_and(3, 4, (struct S){1}));
  printf("comma_tern\n"); printf("r %d\n", f_comma_tern(3, 4, (struct S){1}));
  printf("comma_param\n"); printf("r %d\n", f_comma_param(3, 4, (struct S){1}));
  printf("comma_const\n"); printf("r %d\n", f_comma_const(3, 4, (struct S){1}));
  printf("comma_asg\n"); printf("r %d\n", f_comma_asg(3, 4, (struct S){1}));
  printf("comma_inc\n"); printf("r %d\n", f_comma_inc(3, 4, (struct S){1}));
  printf("void_local\n"); printf("r %d\n", f_void_local(3, 4, (struct S){1}));
  printf("void_struct\n"); printf("r %d\n", f_void_struct(3, 4, (struct S){1}));
  printf("void_expr\n"); printf("r %d\n", f_void_expr(3, 4, (struct S){1}));
  printf("void_ptr\n"); printf("r %d\n", f_void_ptr(3, 4, (struct S){1}));
  printf("void_param\n"); printf("r %d\n", f_void_param(3, 4, (struct S){1}));
  printf("void_tern\n"); printf("r %d\n", f_void_tern(3, 4, (struct S){1}));
  printf("stmt_name\n"); printf("r %d\n", f_stmt_name(3, 4, (struct S){1}));
  printf("stmt_op\n"); printf("r %d\n", f_stmt_op(3, 4, (struct S){1}));
  printf("stmt_cast\n"); printf("r %d\n", f_stmt_cast(3, 4, (struct S){1}));
  printf("stmt_deref\n"); printf("r %d\n", f_stmt_deref(3, 4, (struct S){1}));
  printf("stmt_const\n"); printf("r %d\n", f_stmt_const(3, 4, (struct S){1}));
  printf("stmt_addr\n"); printf("r %d\n", f_stmt_addr(3, 4, (struct S){1}));
  printf("stmt_sizeof\n"); printf("r %d\n", f_stmt_sizeof(3, 4, (struct S){1}));
  printf("stmt_div\n"); printf("r %d\n", f_stmt_div(3, 4, (struct S){1}));
  printf("decl_only\n"); printf("r %d\n", f_decl_only(3, 4, (struct S){1}));
  printf("decl_init\n"); printf("r %d\n", f_decl_init(3, 4, (struct S){1}));
  printf("decl_call\n"); printf("r %d\n", f_decl_call(3, 4, (struct S){1}));
  printf("decl_struct\n"); printf("r %d\n", f_decl_struct(3, 4, (struct S){1}));
  printf("decl_static\n"); printf("r %d\n", f_decl_static(3, 4, (struct S){1}));
  printf("decl_const\n"); printf("r %d\n", f_decl_const(3, 4, (struct S){1}));
  printf("decl_vla\n"); printf("r %d\n", f_decl_vla(3, 4, (struct S){1}));
  printf("decl_fnptr\n"); printf("r %d\n", f_decl_fnptr(3, 4, (struct S){1}));
  printf("decl_float\n"); printf("r %d\n", f_decl_float(3, 4, (struct S){1}));
  printf("decl_attr\n"); printf("r %d\n", f_decl_attr(3, 4, (struct S){1}));
  printf("decl_extern\n"); printf("r %d\n", f_decl_extern(3, 4, (struct S){1}));
  printf("decl_nested\n"); printf("r %d\n", f_decl_nested(3, 4, (struct S){1}));
  printf("asg_only\n"); printf("r %d\n", f_asg_only(3, 4, (struct S){1}));
  printf("asg_twice\n"); printf("r %d\n", f_asg_twice(3, 4, (struct S){1}));
  printf("asg_op\n"); printf("r %d\n", f_asg_op(3, 4, (struct S){1}));
  printf("asg_member\n"); printf("r %d\n", f_asg_member(3, 4, (struct S){1}));
  printf("asg_elem\n"); printf("r %d\n", f_asg_elem(3, 4, (struct S){1}));
  printf("asg_ptr\n"); printf("r %d\n", f_asg_ptr(3, 4, (struct S){1}));
  printf("asg_chain\n"); printf("r %d\n", f_asg_chain(3, 4, (struct S){1}));
  printf("asg_chain2\n"); printf("r %d\n", f_asg_chain2(3, 4, (struct S){1}));
  printf("asg_struct\n"); printf("r %d\n", f_asg_struct(3, 4, (struct S){1}));
  printf("asg_loop\n"); printf("r %d\n", f_asg_loop(3, 4, (struct S){1}));
  printf("asg_branch\n"); printf("r %d\n", f_asg_branch(3, 4, (struct S){1}));
  printf("asg_self\n"); printf("r %d\n", f_asg_self(3, 4, (struct S){1}));
  printf("asg_param\n"); printf("r %d\n", f_asg_param(3, 4, (struct S){1}));
  printf("asg_selfop\n"); printf("r %d\n", f_asg_selfop(3, 4, (struct S){1}));
  printf("sizeof_only\n"); printf("r %d\n", f_sizeof_only(3, 4, (struct S){1}));
  printf("sizeof_init\n"); printf("r %d\n", f_sizeof_init(3, 4, (struct S){1}));
  printf("sizeof_arr\n"); printf("r %d\n", f_sizeof_arr(3, 4, (struct S){1}));
  printf("typeof_only\n"); printf("r %d\n", f_typeof_only(3, 4, (struct S){1}));
  printf("alignof_only\n"); printf("r %d\n", f_alignof_only(3, 4, (struct S){1}));
  printf("generic_only\n"); printf("r %d\n", f_generic_only(3, 4, (struct S){1}));
  printf("offs_only\n"); printf("r %d\n", f_offs_only(3, 4, (struct S){1}));
  printf("types_comp\n"); printf("r %d\n", f_types_comp(3, 4, (struct S){1}));
  printf("dead_return\n"); printf("r %d\n", f_dead_return(3, 4, (struct S){1}));
  printf("dead_return2\n"); printf("r %d\n", f_dead_return2(3, 4, (struct S){1}));
  printf("dead_goto\n"); printf("r %d\n", f_dead_goto(3, 4, (struct S){1}));
  printf("dead_goto2\n"); printf("r %d\n", f_dead_goto2(3, 4, (struct S){1}));
  printf("dead_break\n"); printf("r %d\n", f_dead_break(3, 4, (struct S){1}));
  printf("dead_cont\n"); printf("r %d\n", f_dead_cont(3, 4, (struct S){1}));
  printf("dead_if0\n"); printf("r %d\n", f_dead_if0(3, 4, (struct S){1}));
  printf("dead_if1\n"); printf("r %d\n", f_dead_if1(3, 4, (struct S){1}));
  printf("dead_while0\n"); printf("r %d\n", f_dead_while0(3, 4, (struct S){1}));
  printf("dead_for0\n"); printf("r %d\n", f_dead_for0(3, 4, (struct S){1}));
  printf("dead_and0\n"); printf("r %d\n", f_dead_and0(3, 4, (struct S){1}));
  printf("dead_tern\n"); printf("r %d\n", f_dead_tern(3, 4, (struct S){1}));
  printf("dead_switch2\n"); printf("r %d\n", f_dead_switch2(3, 4, (struct S){1}));
  printf("dead_unreach\n"); printf("r %d\n", f_dead_unreach(3, 4, (struct S){1}));
  printf("dead_ret_label\n"); printf("r %d\n", f_dead_ret_label(3, 4, (struct S){1}));
  printf("inf_loop\n"); printf("r %d\n", f_inf_loop(3, 4, (struct S){1}));
  printf("label_unused\n"); printf("r %d\n", f_label_unused(3, 4, (struct S){1}));
  printf("label_dead\n"); printf("r %d\n", f_label_dead(3, 4, (struct S){1}));
  printf("label_addr\n"); printf("r %d\n", f_label_addr(3, 4, (struct S){1}));
  printf("label_loop\n"); printf("r %d\n", f_label_loop(3, 4, (struct S){1}));
  printf("sx_unused\n"); printf("r %d\n", f_sx_unused(3, 4, (struct S){1}));
  printf("sx_value\n"); printf("r %d\n", f_sx_value(3, 4, (struct S){1}));
  printf("sx_void\n"); printf("r %d\n", f_sx_void(3, 4, (struct S){1}));
  printf("tern_same\n"); printf("r %d\n", f_tern_same(3, 4, (struct S){1}));
  printf("and_dead_rhs\n"); printf("r %d\n", f_and_dead_rhs(3, 4, (struct S){1}));
  printf("mul0\n"); printf("r %d\n", f_mul0(3, 4, (struct S){1}));
  printf("and0\n"); printf("r %d\n", f_and0(3, 4, (struct S){1}));
  printf("elvis\n"); printf("r %d\n", f_elvis(3, 4, (struct S){1}));
  printf("loop_var\n"); printf("r %d\n", f_loop_var(3, 4, (struct S){1}));
  printf("loop_count\n"); printf("r %d\n", f_loop_count(3, 4, (struct S){1}));
  printf("switch_decl\n"); printf("r %d\n", f_switch_decl(3, 4, (struct S){1}));
  printf("memcpy_only\n"); printf("r %d\n", f_memcpy_only(3, 4, (struct S){1}));
  printf("memset_only\n"); printf("r %d\n", f_memset_only(3, 4, (struct S){1}));
  printf("addr_only\n"); printf("r %d\n", f_addr_only(3, 4, (struct S){1}));
  printf("addr_cmp\n"); printf("r %d\n", f_addr_cmp(3, 4, (struct S){1}));
  printf("ret_unused\n"); printf("r %d\n", f_ret_unused(3, 4, (struct S){1}));
  printf("ret_unused_s\n"); printf("r %d\n", f_ret_unused_s(3, 4, (struct S){1}));
  printf("asm_in\n"); printf("r %d\n", f_asm_in(3, 4, (struct S){1}));
  printf("asm_out\n"); printf("r %d\n", f_asm_out(3, 4, (struct S){1}));
  printf("clit\n"); printf("r %d\n", f_clit(3, 4, (struct S){1}));
  printf("va\n"); printf("r %d\n", f_va(3, 4, (struct S){1}));
  printf("cleanup\n"); printf("r %d\n", f_cleanup(3, 4, (struct S){1}));
  printf("reg\n"); printf("r %d\n", f_reg(3, 4, (struct S){1}));
  printf("bitf\n"); printf("r %d\n", f_bitf(3, 4, (struct S){1}));
  printf("cast_drop\n"); printf("r %d\n", f_cast_drop(3, 4, (struct S){1}));
  printf("auto_ty\n"); printf("r %d\n", f_auto_ty(3, 4, (struct S){1}));
  printf("volatile_d\n"); printf("r %d\n", f_volatile_d(3, 4, (struct S){1}));
  return 0;
}
