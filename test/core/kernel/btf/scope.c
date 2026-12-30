/* kbtf-1226: what an enumerator spelled outside every function keeps (doc/core/BTF.md). */
enum e_used_struct { A1 = 2 }; struct s_a { int a[A1]; };
struct s_a va;
enum e_unused_struct { B1 = 2 }; struct s_b { int a[B1]; };
extern int xb;
enum e_unused_struct2 { C1 = 2 }; struct s_c { int a[C1]; };
static int vc_unused;
enum e_unused_struct3 { C2 = 2 }; struct s_c2 { int a[C2]; };
int vc_defined;
enum e_after_vars { D1 = 2 }; struct s_d { int a[D1]; };
int f1(struct s_d *p) { return p->a[0] + xb; }
enum e_typedef { F1 = 2 }; typedef int td_f[F1];
enum e_value { G1 = 2 }; enum e_of_value { G2 = G1 + 1 };
enum e_value2 { G3 = 2 }; enum e_of_value2 { G4 = G3 + 1 };
int f2(void) { return G4; }
enum e_bits { H1 = 2 }; struct s_h { int a : H1; };
int f3(struct s_h *p) { return p->a; }
enum e_proto { I1 = 2 }; int proto(int a[I1]);
enum e_assert { J1 = 2 }; _Static_assert(J1 == 2, "j");
enum e_unused_inline { K1 = 2 }; static inline int uninl(void) { return K1; }
int f4(void) { return 0; }
enum e_extern { L1 = 2 }; extern int xl[L1];
int f5(void) { extern int g5(int); enum e_local { M1 = 3 }; struct s_loc { int a[M1]; } l = {{ 0 }}; return g5(l.a[1]); }
const char *f6(void) { return __func__; }
enum e_table { N1 = 3 }; struct s_n { int a[N1]; }; const char *const table[] = { "a", "b" }; static const char *const unnamed_by_any[] = { "a", "b", "c", "d" };
enum e_no_object { O1 = 3 }; struct s_o { int a[O1]; };
