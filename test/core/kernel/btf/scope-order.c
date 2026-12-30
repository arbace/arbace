/* kbtf-1226: which object takes what was spelled before it (doc/core/BTF.md). */
enum e_autolocal { A1 = 2 }; struct s_a { int a[A1]; };
int h1(int x) { int l = x; return l; }
int v1;
enum e_staticlocal_unemitted { B1 = 2 }; struct s_b { int a[B1]; };
static inline int uninl(void) { static int sl; return sl++; }
int v2;
enum e_staticlocal { C1 = 2 }; struct s_c { int a[C1]; };
int h3(void) { static int sm; return sm++; }
int v3;
enum e_folded { D1 = 2 }; struct s_d { int a[D1]; };
static const int fold = 7;
int h4(void) { return fold; }
enum e_tentative_first { E1 = 2 }; struct s_e { int a[E1]; };
static int tent;
enum e_tentative_second { E2 = 2 }; struct s_e2 { int a[E2]; };
static int tent;
int *h5(void) { return &tent; }
enum e_castfs { F1 = 2 }; struct s_f { int a[(int)(enum e_castfs)2]; };
struct s_ptrcast { int a; }; _Static_assert((struct s_ptrcast *)0 == 0, "p");
int v6;
enum e_param { G1 = 2 }; int h7(int (*p)[G1]) { return (*p)[0]; }
enum e_init { H1 = 2 }; int v7 = H1;
enum e_reg_extinit { I1 = 2 }; int v8[I1];
enum e_localextern { J1 = 2 }; struct s_j { int a[J1]; };
int h8(void) { extern int le; return le; }
int v9;
enum e_volatileauto { K1 = 2 }; struct s_k { int a[K1]; };
static inline int uninl2(int x) { int q = x; return q; }
int v10;
enum e_group { L1 = 2 }; struct s_l { int a[L1]; }; static int g1, g2; int *h9(void) { return &g2; }
enum e_group2 { M1 = 2 }; struct s_m { int a[M1]; }; static int g3, g4; int *h10(void) { return &g3; }
enum e_proto { N1 = 2 }; struct s_n { int a[N1]; }; int proto(int); typedef int tt; int v11;
