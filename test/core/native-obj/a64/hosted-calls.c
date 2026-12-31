/* Our own writing: test/core/native-obj/hosted/calls.py 5 20 14 arm64.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant-arm64: aggr-split
 * nobj-mutant-arm64: aggr-late
 * nobj-mutant-arm64: aggr-pair
 * nobj-mutant-arm64: aggr-hidden
 * nobj-mutant-arm64: aggr-even
 * nobj-mutant-arm64: float-as-double
 * nobj-mutant-arm64: vec-seven
 * nobj-mutant-arm64: vec-late
 * nobj-mutant-arm64: vec-narrow
 * nobj-mutant-arm64: vec-half
 * nobj-mutant-arm64: vec-result
 * nobj-mutant-arm64: va-floats
 * nobj-mutant-arm64: va-first
 * nobj-mutant-arm64: va-first-vec
 * nobj-mutant-arm64: va-float-step
 * nobj-mutant-arm64: va-stack
 * nobj-mutant-arm64: va-save
 */
struct Sdd { double a, b; };
struct Sld { long a; double b; };
struct Sdl { double a; long b; };
struct Sff { float a, b; };
struct Sfff { float a, b, c; };
struct Sfi { float a; int b; };
struct Sifd { int a; float b; double c; };
struct Slll { long a, b, c; };
struct Sx { long double a; };
struct Sccc { char a, b, c; };
struct Sd { double a; };
struct Sf { float a; };
struct Scd { char a; double b; };
struct Sffff { float a, b, c, d; };
struct Sddd { double a, b, c; };
struct Siiff { int a, b; float c, d; };
struct Sfl { float a; long b; };
struct Sl { long a; };
struct Sll { long a, b; };
struct Sffi { float a, b; int c; };
struct Sdddd { double a, b, c, d; };
struct Sxx { long double a, b; };
struct Sxxxx { long double a, b, c, d; };
struct Sxl { long double a; long b; };
struct Sddddd { double a, b, c, d, e; };
struct Sfd { float a; double b; };
union Ud { double a; long b; };
union Uf { float a; int b; };
union Uaf { float a; float v[3]; };
union Und { struct { double a; struct { double b[2]; } c; } n; double a; };
union Uti { long a; __int128 b; };
union Ual { long a; long b[2]; } __attribute__((aligned(16)));
void make_sc(signed char *p, int k); void show_sc(const signed char *p);
void make_us(unsigned short *p, int k); void show_us(const unsigned short *p);
void make_si(int *p, int k); void show_si(const int *p);
void make_ui(unsigned *p, int k); void show_ui(const unsigned *p);
void make_sl(long *p, int k); void show_sl(const long *p);
void make_ul(unsigned long *p, int k); void show_ul(const unsigned long *p);
void make_bo(_Bool *p, int k); void show_bo(const _Bool *p);
void make_pt(char **p, int k); void show_pt(char *const *p);
void make_fl(float *p, int k); void show_fl(const float *p);
void make_db(double *p, int k); void show_db(const double *p);
void make_ld(long double *p, int k); void show_ld(const long double *p);
void make_cf(_Complex float *p, int k); void show_cf(const _Complex float *p);
void make_cd(_Complex double *p, int k); void show_cd(const _Complex double *p);
void make_ti(__int128 *p, int k); void show_ti(const __int128 *p);
void make_cl(_Complex long double *p, int k); void show_cl(const _Complex long double *p);
void make_Sdd(struct Sdd *p, int k); void show_Sdd(const struct Sdd *p);
void make_Sld(struct Sld *p, int k); void show_Sld(const struct Sld *p);
void make_Sdl(struct Sdl *p, int k); void show_Sdl(const struct Sdl *p);
void make_Sff(struct Sff *p, int k); void show_Sff(const struct Sff *p);
void make_Sfff(struct Sfff *p, int k); void show_Sfff(const struct Sfff *p);
void make_Sfi(struct Sfi *p, int k); void show_Sfi(const struct Sfi *p);
void make_Sifd(struct Sifd *p, int k); void show_Sifd(const struct Sifd *p);
void make_Slll(struct Slll *p, int k); void show_Slll(const struct Slll *p);
void make_Sx(struct Sx *p, int k); void show_Sx(const struct Sx *p);
void make_Sccc(struct Sccc *p, int k); void show_Sccc(const struct Sccc *p);
void make_Sd(struct Sd *p, int k); void show_Sd(const struct Sd *p);
void make_Sf(struct Sf *p, int k); void show_Sf(const struct Sf *p);
void make_Scd(struct Scd *p, int k); void show_Scd(const struct Scd *p);
void make_Sffff(struct Sffff *p, int k); void show_Sffff(const struct Sffff *p);
void make_Sddd(struct Sddd *p, int k); void show_Sddd(const struct Sddd *p);
void make_Siiff(struct Siiff *p, int k); void show_Siiff(const struct Siiff *p);
void make_Sfl(struct Sfl *p, int k); void show_Sfl(const struct Sfl *p);
void make_Sl(struct Sl *p, int k); void show_Sl(const struct Sl *p);
void make_Sll(struct Sll *p, int k); void show_Sll(const struct Sll *p);
void make_Sffi(struct Sffi *p, int k); void show_Sffi(const struct Sffi *p);
void make_Sdddd(struct Sdddd *p, int k); void show_Sdddd(const struct Sdddd *p);
void make_Sxx(struct Sxx *p, int k); void show_Sxx(const struct Sxx *p);
void make_Sxxxx(struct Sxxxx *p, int k); void show_Sxxxx(const struct Sxxxx *p);
void make_Sxl(struct Sxl *p, int k); void show_Sxl(const struct Sxl *p);
void make_Sddddd(struct Sddddd *p, int k); void show_Sddddd(const struct Sddddd *p);
void make_Sfd(struct Sfd *p, int k); void show_Sfd(const struct Sfd *p);
void make_Ud(union Ud *p, int k); void show_Ud(const union Ud *p);
void make_Uf(union Uf *p, int k); void show_Uf(const union Uf *p);
void make_Uaf(union Uaf *p, int k); void show_Uaf(const union Uaf *p);
void make_Und(union Und *p, int k); void show_Und(const union Und *p);
void make_Uti(union Uti *p, int k); void show_Uti(const union Uti *p);
void make_Ual(union Ual *p, int k); void show_Ual(const union Ual *p);
struct Sdddd a_0(double, double, double, double, double, double, struct Sddd, double, float, struct Sf);
struct Sdddd c_0(double, double, double, double, double, double, struct Sddd, double, float, struct Sf);
void b_0(void);
struct Sxxxx a_1(long double, long double, long double, long double, long double, long double, long double, struct Sxx, long double, double, int);
struct Sxxxx c_1(long double, long double, long double, long double, long double, long double, long double, struct Sxx, long double, double, int);
void b_1(void);
union Uti a_2(int, __int128, long, union Uti, int, __int128, long, __int128);
union Uti c_2(int, __int128, long, union Uti, int, __int128, long, __int128);
void b_2(void);
struct Slll a_3(struct Slll, long, union Ual, long, long, long, long, long, struct Sll, int);
struct Slll c_3(struct Slll, long, union Ual, long, long, long, long, long, struct Sll, int);
void b_3(void);
union Und a_4(struct Sffff, union Uaf, struct Sff, struct Sf, float, unsigned short, long double);
union Und c_4(struct Sffff, union Uaf, struct Sff, struct Sf, float, unsigned short, long double);
void b_4(void);
_Complex long double a_5(long double, long double, long double, long double, long double, _Complex long double, _Complex long double, _Complex float, float);
_Complex long double c_5(long double, long double, long double, long double, long double, _Complex long double, _Complex long double, _Complex float, float);
void b_5(void);
struct Sfff a_6(struct Sddddd, struct Sxl, struct Sfd, _Complex float, _Complex double, struct Sdddd, _Complex double, _Complex float);
struct Sfff c_6(struct Sddddd, struct Sxl, struct Sfd, _Complex float, _Complex double, struct Sdddd, _Complex double, _Complex float);
void b_6(void);
union Uaf a_7(struct Siiff);
union Uaf c_7(struct Siiff);
void b_7(void);
struct Sccc a_8(struct Siiff, unsigned short, unsigned long, struct Sld);
struct Sccc c_8(struct Siiff, unsigned short, unsigned long, struct Sld);
void b_8(void);
long a_9(void);
long c_9(void);
void b_9(void);
struct Scd a_10(union Und, struct Sxl, struct Sddddd, struct Sffff, struct Sfi, union Und, struct Sfi, double, double);
struct Scd c_10(union Und, struct Sxl, struct Sddddd, struct Sffff, struct Sfi, union Und, struct Sfi, double, double);
void b_10(void);
unsigned a_11(void);
unsigned c_11(void);
void b_11(void);
struct Sfff a_12(union Uti, struct Sdl, struct Sdl, struct Sddd, __int128, struct Sxl, unsigned long, struct Sx, struct Sfl);
struct Sfff c_12(union Uti, struct Sdl, struct Sdl, struct Sddd, __int128, struct Sxl, unsigned long, struct Sx, struct Sfl);
void b_12(void);
struct Sxx a_13(void);
struct Sxx c_13(void);
void b_13(void);
struct Sx a_14(signed char);
struct Sx c_14(signed char);
void b_14(void);
struct Sffff a_15(int, float);
struct Sffff c_15(int, float);
void b_15(void);
struct Sifd a_16(struct Sxl, struct Sxxxx, struct Sdl, struct Sffff, struct Siiff, union Ud, struct Sld, struct Sl, double, signed char, struct Sll, struct Slll);
struct Sifd c_16(struct Sxl, struct Sxxxx, struct Sdl, struct Sffff, struct Siiff, union Ud, struct Sld, struct Sl, double, signed char, struct Sll, struct Slll);
void b_16(void);
union Uaf a_17(int, struct Sxxxx, float, struct Sf, union Und, struct Siiff, long, double, union Uf, long, struct Sccc, struct Sdd);
union Uaf c_17(int, struct Sxxxx, float, struct Sf, union Und, struct Siiff, long, double, union Uf, long, struct Sccc, struct Sdd);
void b_17(void);
struct Sx a_18(double, union Uaf, struct Sfi, float, int, float, struct Sxxxx, double, union Uti, struct Sdddd, struct Sxl, struct Sld, __int128, long, unsigned short, _Complex float);
struct Sx c_18(double, union Uaf, struct Sfi, float, int, float, struct Sxxxx, double, union Uti, struct Sdddd, struct Sxl, struct Sld, __int128, long, unsigned short, _Complex float);
void b_18(void);
__int128 a_19(double, union Uf, struct Sddd);
__int128 c_19(double, union Uf, struct Sddd);
void b_19(void);
int a_20(int, struct Sdddd, ...);
int c_20(int, struct Sdddd, ...);
void b_20(void);
int a_21(int, signed char, ...);
int c_21(int, signed char, ...);
void b_21(void);
int a_22(int, ...);
int c_22(int, ...);
void b_22(void);
int a_23(int, ...);
int c_23(int, ...);
void b_23(void);
int a_24(int, ...);
int c_24(int, ...);
void b_24(void);
int a_25(int, int, float, ...);
int c_25(int, int, float, ...);
void b_25(void);
int a_26(int, long double, int, ...);
int c_26(int, long double, int, ...);
void b_26(void);
int a_27(int, ...);
int c_27(int, ...);
void b_27(void);
int a_28(int, ...);
int c_28(int, ...);
void b_28(void);
int a_29(int, long, ...);
int c_29(int, long, ...);
void b_29(void);
int a_30(int, long, struct Sffff, ...);
int c_30(int, long, struct Sffff, ...);
void b_30(void);
int a_31(int, struct Sifd, long double, ...);
int c_31(int, struct Sifd, long double, ...);
void b_31(void);
int a_32(int, ...);
int c_32(int, ...);
void b_32(void);
int a_33(int, ...);
int c_33(int, ...);
void b_33(void);
struct Sdddd a_0(double p0, double p1, double p2, double p3, double p4, double p5, struct Sddd p6, double p7, float p8, struct Sf p9) { show_db(&p0); show_db(&p1); show_db(&p2); show_db(&p3); show_db(&p4); show_db(&p5); show_Sddd(&p6); show_db(&p7); show_fl(&p8); show_Sf(&p9); struct Sdddd r; make_Sdddd(&r, 888); return r; }
struct Sxxxx a_1(long double p0, long double p1, long double p2, long double p3, long double p4, long double p5, long double p6, struct Sxx p7, long double p8, double p9, int p10) { show_ld(&p0); show_ld(&p1); show_ld(&p2); show_ld(&p3); show_ld(&p4); show_ld(&p5); show_ld(&p6); show_Sxx(&p7); show_ld(&p8); show_db(&p9); show_si(&p10); struct Sxxxx r; make_Sxxxx(&r, 369); return r; }
union Uti a_2(int p0, __int128 p1, long p2, union Uti p3, int p4, __int128 p5, long p6, __int128 p7) { show_si(&p0); show_ti(&p1); show_sl(&p2); show_Uti(&p3); show_si(&p4); show_ti(&p5); show_sl(&p6); show_ti(&p7); union Uti r; make_Uti(&r, 47); return r; }
struct Slll a_3(struct Slll p0, long p1, union Ual p2, long p3, long p4, long p5, long p6, long p7, struct Sll p8, int p9) { show_Slll(&p0); show_sl(&p1); show_Ual(&p2); show_sl(&p3); show_sl(&p4); show_sl(&p5); show_sl(&p6); show_sl(&p7); show_Sll(&p8); show_si(&p9); struct Slll r; make_Slll(&r, 324); return r; }
union Und a_4(struct Sffff p0, union Uaf p1, struct Sff p2, struct Sf p3, float p4, unsigned short p5, long double p6) { show_Sffff(&p0); show_Uaf(&p1); show_Sff(&p2); show_Sf(&p3); show_fl(&p4); show_us(&p5); show_ld(&p6); union Und r; make_Und(&r, 944); return r; }
_Complex long double a_5(long double p0, long double p1, long double p2, long double p3, long double p4, _Complex long double p5, _Complex long double p6, _Complex float p7, float p8) { show_ld(&p0); show_ld(&p1); show_ld(&p2); show_ld(&p3); show_ld(&p4); show_cl(&p5); show_cl(&p6); show_cf(&p7); show_fl(&p8); _Complex long double r; make_cl(&r, 814); return r; }
struct Sfff a_6(struct Sddddd p0, struct Sxl p1, struct Sfd p2, _Complex float p3, _Complex double p4, struct Sdddd p5, _Complex double p6, _Complex float p7) { show_Sddddd(&p0); show_Sxl(&p1); show_Sfd(&p2); show_cf(&p3); show_cd(&p4); show_Sdddd(&p5); show_cd(&p6); show_cf(&p7); struct Sfff r; make_Sfff(&r, 659); return r; }
union Uaf a_7(struct Siiff p0) { show_Siiff(&p0); union Uaf r; make_Uaf(&r, 747); return r; }
struct Sccc a_8(struct Siiff p0, unsigned short p1, unsigned long p2, struct Sld p3) { show_Siiff(&p0); show_us(&p1); show_ul(&p2); show_Sld(&p3); struct Sccc r; make_Sccc(&r, 665); return r; }
long a_9(void) { long r; make_sl(&r, 425); return r; }
struct Scd a_10(union Und p0, struct Sxl p1, struct Sddddd p2, struct Sffff p3, struct Sfi p4, union Und p5, struct Sfi p6, double p7, double p8) { show_Und(&p0); show_Sxl(&p1); show_Sddddd(&p2); show_Sffff(&p3); show_Sfi(&p4); show_Und(&p5); show_Sfi(&p6); show_db(&p7); show_db(&p8); struct Scd r; make_Scd(&r, 524); return r; }
unsigned a_11(void) { unsigned r; make_ui(&r, 391); return r; }
struct Sfff a_12(union Uti p0, struct Sdl p1, struct Sdl p2, struct Sddd p3, __int128 p4, struct Sxl p5, unsigned long p6, struct Sx p7, struct Sfl p8) { show_Uti(&p0); show_Sdl(&p1); show_Sdl(&p2); show_Sddd(&p3); show_ti(&p4); show_Sxl(&p5); show_ul(&p6); show_Sx(&p7); show_Sfl(&p8); struct Sfff r; make_Sfff(&r, 308); return r; }
struct Sxx a_13(void) { struct Sxx r; make_Sxx(&r, 251); return r; }
struct Sx a_14(signed char p0) { show_sc(&p0); struct Sx r; make_Sx(&r, 129); return r; }
struct Sffff a_15(int p0, float p1) { show_si(&p0); show_fl(&p1); struct Sffff r; make_Sffff(&r, 466); return r; }
struct Sifd a_16(struct Sxl p0, struct Sxxxx p1, struct Sdl p2, struct Sffff p3, struct Siiff p4, union Ud p5, struct Sld p6, struct Sl p7, double p8, signed char p9, struct Sll p10, struct Slll p11) { show_Sxl(&p0); show_Sxxxx(&p1); show_Sdl(&p2); show_Sffff(&p3); show_Siiff(&p4); show_Ud(&p5); show_Sld(&p6); show_Sl(&p7); show_db(&p8); show_sc(&p9); show_Sll(&p10); show_Slll(&p11); struct Sifd r; make_Sifd(&r, 663); return r; }
union Uaf a_17(int p0, struct Sxxxx p1, float p2, struct Sf p3, union Und p4, struct Siiff p5, long p6, double p7, union Uf p8, long p9, struct Sccc p10, struct Sdd p11) { show_si(&p0); show_Sxxxx(&p1); show_fl(&p2); show_Sf(&p3); show_Und(&p4); show_Siiff(&p5); show_sl(&p6); show_db(&p7); show_Uf(&p8); show_sl(&p9); show_Sccc(&p10); show_Sdd(&p11); union Uaf r; make_Uaf(&r, 165); return r; }
struct Sx a_18(double p0, union Uaf p1, struct Sfi p2, float p3, int p4, float p5, struct Sxxxx p6, double p7, union Uti p8, struct Sdddd p9, struct Sxl p10, struct Sld p11, __int128 p12, long p13, unsigned short p14, _Complex float p15) { show_db(&p0); show_Uaf(&p1); show_Sfi(&p2); show_fl(&p3); show_si(&p4); show_fl(&p5); show_Sxxxx(&p6); show_db(&p7); show_Uti(&p8); show_Sdddd(&p9); show_Sxl(&p10); show_Sld(&p11); show_ti(&p12); show_sl(&p13); show_us(&p14); show_cf(&p15); struct Sx r; make_Sx(&r, 586); return r; }
__int128 a_19(double p0, union Uf p1, struct Sddd p2) { show_db(&p0); show_Uf(&p1); show_Sddd(&p2); __int128 r; make_ti(&r, 815); return r; }
int a_20(int n, struct Sdddd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sdddd(&p0); { union Und x = __builtin_va_arg(l, union Und); show_Und(&x); } { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } __builtin_va_copy(m, l); { int x = __builtin_va_arg(l, int); show_si(&x); } { union Ual x = __builtin_va_arg(l, union Ual); show_Ual(&x); } { double x = __builtin_va_arg(l, double); show_db(&x); } { double x = __builtin_va_arg(l, double); show_db(&x); } { int x = __builtin_va_arg(m, int); show_si(&x); } __builtin_va_end(l); return n + 7; }
int a_21(int n, signed char p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_sc(&p0); { __int128 x = __builtin_va_arg(l, __int128); show_ti(&x); } { union Uaf x = __builtin_va_arg(l, union Uaf); show_Uaf(&x); } __builtin_va_copy(m, l); { union Uf x = __builtin_va_arg(l, union Uf); show_Uf(&x); } { _Complex long double x = __builtin_va_arg(l, _Complex long double); show_cl(&x); } { struct Sfff x = __builtin_va_arg(l, struct Sfff); show_Sfff(&x); } { double x = __builtin_va_arg(l, double); show_db(&x); } { union Uf x = __builtin_va_arg(m, union Uf); show_Uf(&x); } __builtin_va_end(l); return n + 7; }
int a_22(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Sddd x = __builtin_va_arg(l, struct Sddd); show_Sddd(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } __builtin_va_copy(m, l); { union Ud x = __builtin_va_arg(l, union Ud); show_Ud(&x); } { union Ud x = __builtin_va_arg(m, union Ud); show_Ud(&x); } __builtin_va_end(l); return n + 3; }
int a_23(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { int x = __builtin_va_arg(l, int); show_si(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } __builtin_va_copy(m, l); { struct Sddddd x = __builtin_va_arg(l, struct Sddddd); show_Sddddd(&x); } { char * x = __builtin_va_arg(l, char *); show_pt(&x); } { struct Sdddd x = __builtin_va_arg(l, struct Sdddd); show_Sdddd(&x); } { _Complex long double x = __builtin_va_arg(l, _Complex long double); show_cl(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } { long double x = __builtin_va_arg(l, long double); show_ld(&x); } { union Ual x = __builtin_va_arg(l, union Ual); show_Ual(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } { struct Sl x = __builtin_va_arg(l, struct Sl); show_Sl(&x); } { struct Sccc x = __builtin_va_arg(l, struct Sccc); show_Sccc(&x); } { struct Sddd x = __builtin_va_arg(l, struct Sddd); show_Sddd(&x); } { struct Scd x = __builtin_va_arg(l, struct Scd); show_Scd(&x); } { struct Sddddd x = __builtin_va_arg(m, struct Sddddd); show_Sddddd(&x); } __builtin_va_end(l); return n + 14; }
int a_24(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { unsigned x = __builtin_va_arg(l, unsigned); show_ui(&x); } { struct Sdddd x = __builtin_va_arg(l, struct Sdddd); show_Sdddd(&x); } __builtin_va_copy(m, l); { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } { struct Sx x = __builtin_va_arg(l, struct Sx); show_Sx(&x); } { union Ual x = __builtin_va_arg(l, union Ual); show_Ual(&x); } { struct Sdl x = __builtin_va_arg(m, struct Sdl); show_Sdl(&x); } __builtin_va_end(l); return n + 6; }
int a_25(int n, int p0, float p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_si(&p0); show_fl(&p1); { struct Sfi x = __builtin_va_arg(l, struct Sfi); show_Sfi(&x); } __builtin_va_end(l); return n + 3; }
int a_26(int n, long double p0, int p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_ld(&p0); show_si(&p1); { union Und x = __builtin_va_arg(l, union Und); show_Und(&x); } __builtin_va_end(l); return n + 3; }
int a_27(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { long double x = __builtin_va_arg(l, long double); show_ld(&x); } { union Uaf x = __builtin_va_arg(l, union Uaf); show_Uaf(&x); } __builtin_va_copy(m, l); { struct Sxx x = __builtin_va_arg(l, struct Sxx); show_Sxx(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { union Ual x = __builtin_va_arg(l, union Ual); show_Ual(&x); } { char * x = __builtin_va_arg(l, char *); show_pt(&x); } { unsigned x = __builtin_va_arg(l, unsigned); show_ui(&x); } { struct Sl x = __builtin_va_arg(l, struct Sl); show_Sl(&x); } { struct Scd x = __builtin_va_arg(l, struct Scd); show_Scd(&x); } { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } { struct Sxx x = __builtin_va_arg(m, struct Sxx); show_Sxx(&x); } __builtin_va_end(l); return n + 10; }
int a_28(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { _Complex long double x = __builtin_va_arg(l, _Complex long double); show_cl(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } __builtin_va_end(l); return n + 2; }
int a_29(int n, long p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_sl(&p0); { long x = __builtin_va_arg(l, long); show_sl(&x); } { long double x = __builtin_va_arg(l, long double); show_ld(&x); } __builtin_va_copy(m, l); { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } { struct Sd x = __builtin_va_arg(l, struct Sd); show_Sd(&x); } { long double x = __builtin_va_arg(l, long double); show_ld(&x); } { unsigned x = __builtin_va_arg(l, unsigned); show_ui(&x); } { struct Sfl x = __builtin_va_arg(l, struct Sfl); show_Sfl(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } { double x = __builtin_va_arg(l, double); show_db(&x); } { long x = __builtin_va_arg(m, long); show_sl(&x); } __builtin_va_end(l); return n + 11; }
int a_30(int n, long p0, struct Sffff p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_sl(&p0); show_Sffff(&p1); { struct Sl x = __builtin_va_arg(l, struct Sl); show_Sl(&x); } __builtin_va_end(l); return n + 3; }
int a_31(int n, struct Sifd p0, long double p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_Sifd(&p0); show_ld(&p1); { char * x = __builtin_va_arg(l, char *); show_pt(&x); } { long double x = __builtin_va_arg(l, long double); show_ld(&x); } __builtin_va_copy(m, l); { struct Siiff x = __builtin_va_arg(l, struct Siiff); show_Siiff(&x); } { struct Siiff x = __builtin_va_arg(m, struct Siiff); show_Siiff(&x); } __builtin_va_end(l); return n + 5; }
int a_32(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Sxxxx x = __builtin_va_arg(l, struct Sxxxx); show_Sxxxx(&x); } { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } __builtin_va_end(l); return n + 2; }
int a_33(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } __builtin_va_end(l); return n + 2; }
void b_0(void) { double v0; make_db(&v0, 398); double v1; make_db(&v1, 163); double v2; make_db(&v2, 780); double v3; make_db(&v3, 816); double v4; make_db(&v4, 73); double v5; make_db(&v5, 142); struct Sddd v6; make_Sddd(&v6, 632); double v7; make_db(&v7, 632); float v8; make_fl(&v8, 455); struct Sf v9; make_Sf(&v9, 129); struct Sdddd r = c_0(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9); show_Sdddd(&r); }
void b_1(void) { long double v0; make_ld(&v0, 169); long double v1; make_ld(&v1, 958); long double v2; make_ld(&v2, 149); long double v3; make_ld(&v3, 270); long double v4; make_ld(&v4, 66); long double v5; make_ld(&v5, 339); long double v6; make_ld(&v6, 308); struct Sxx v7; make_Sxx(&v7, 837); long double v8; make_ld(&v8, 617); double v9; make_db(&v9, 600); int v10; make_si(&v10, 3); struct Sxxxx (*volatile f)(long double, long double, long double, long double, long double, long double, long double, struct Sxx, long double, double, int) = c_1; struct Sxxxx r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10); show_Sxxxx(&r); }
void b_2(void) { int v0; make_si(&v0, 185); __int128 v1; make_ti(&v1, 638); long v2; make_sl(&v2, 978); union Uti v3; make_Uti(&v3, 977); int v4; make_si(&v4, 201); __int128 v5; make_ti(&v5, 121); long v6; make_sl(&v6, 773); __int128 v7; make_ti(&v7, 251); union Uti r = c_2(v0, v1, v2, v3, v4, v5, v6, v7); show_Uti(&r); }
void b_3(void) { struct Slll v0; make_Slll(&v0, 181); long v1; make_sl(&v1, 817); union Ual v2; make_Ual(&v2, 80); long v3; make_sl(&v3, 641); long v4; make_sl(&v4, 152); long v5; make_sl(&v5, 738); long v6; make_sl(&v6, 705); long v7; make_sl(&v7, 316); struct Sll v8; make_Sll(&v8, 495); int v9; make_si(&v9, 165); struct Slll (*volatile f)(struct Slll, long, union Ual, long, long, long, long, long, struct Sll, int) = c_3; struct Slll r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9); show_Slll(&r); }
void b_4(void) { struct Sffff v0; make_Sffff(&v0, 872); union Uaf v1; make_Uaf(&v1, 173); struct Sff v2; make_Sff(&v2, 999); struct Sf v3; make_Sf(&v3, 534); float v4; make_fl(&v4, 464); unsigned short v5; make_us(&v5, 983); long double v6; make_ld(&v6, 499); union Und r = c_4(v0, v1, v2, v3, v4, v5, v6); show_Und(&r); }
void b_5(void) { long double v0; make_ld(&v0, 364); long double v1; make_ld(&v1, 711); long double v2; make_ld(&v2, 601); long double v3; make_ld(&v3, 679); long double v4; make_ld(&v4, 35); _Complex long double v5; make_cl(&v5, 777); _Complex long double v6; make_cl(&v6, 313); _Complex float v7; make_cf(&v7, 372); float v8; make_fl(&v8, 572); _Complex long double (*volatile f)(long double, long double, long double, long double, long double, _Complex long double, _Complex long double, _Complex float, float) = c_5; _Complex long double r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8); show_cl(&r); }
void b_6(void) { struct Sddddd v0; make_Sddddd(&v0, 755); struct Sxl v1; make_Sxl(&v1, 960); struct Sfd v2; make_Sfd(&v2, 848); _Complex float v3; make_cf(&v3, 418); _Complex double v4; make_cd(&v4, 358); struct Sdddd v5; make_Sdddd(&v5, 944); _Complex double v6; make_cd(&v6, 863); _Complex float v7; make_cf(&v7, 176); struct Sfff r = c_6(v0, v1, v2, v3, v4, v5, v6, v7); show_Sfff(&r); }
void b_7(void) { struct Siiff v0; make_Siiff(&v0, 175); union Uaf (*volatile f)(struct Siiff) = c_7; union Uaf r = f(v0); show_Uaf(&r); }
void b_8(void) { struct Siiff v0; make_Siiff(&v0, 224); unsigned short v1; make_us(&v1, 777); unsigned long v2; make_ul(&v2, 702); struct Sld v3; make_Sld(&v3, 184); struct Sccc r = c_8(v0, v1, v2, v3); show_Sccc(&r); }
void b_9(void) { long (*volatile f)(void) = c_9; long r = f(); show_sl(&r); }
void b_10(void) { union Und v0; make_Und(&v0, 973); struct Sxl v1; make_Sxl(&v1, 594); struct Sddddd v2; make_Sddddd(&v2, 300); struct Sffff v3; make_Sffff(&v3, 981); struct Sfi v4; make_Sfi(&v4, 360); union Und v5; make_Und(&v5, 838); struct Sfi v6; make_Sfi(&v6, 132); double v7; make_db(&v7, 429); double v8; make_db(&v8, 419); struct Scd r = c_10(v0, v1, v2, v3, v4, v5, v6, v7, v8); show_Scd(&r); }
void b_11(void) { unsigned (*volatile f)(void) = c_11; unsigned r = f(); show_ui(&r); }
void b_12(void) { union Uti v0; make_Uti(&v0, 257); struct Sdl v1; make_Sdl(&v1, 425); struct Sdl v2; make_Sdl(&v2, 20); struct Sddd v3; make_Sddd(&v3, 326); __int128 v4; make_ti(&v4, 967); struct Sxl v5; make_Sxl(&v5, 314); unsigned long v6; make_ul(&v6, 503); struct Sx v7; make_Sx(&v7, 951); struct Sfl v8; make_Sfl(&v8, 293); struct Sfff r = c_12(v0, v1, v2, v3, v4, v5, v6, v7, v8); show_Sfff(&r); }
void b_13(void) { struct Sxx (*volatile f)(void) = c_13; struct Sxx r = f(); show_Sxx(&r); }
void b_14(void) { signed char v0; make_sc(&v0, 289); struct Sx r = c_14(v0); show_Sx(&r); }
void b_15(void) { int v0; make_si(&v0, 938); float v1; make_fl(&v1, 110); struct Sffff (*volatile f)(int, float) = c_15; struct Sffff r = f(v0, v1); show_Sffff(&r); }
void b_16(void) { struct Sxl v0; make_Sxl(&v0, 483); struct Sxxxx v1; make_Sxxxx(&v1, 932); struct Sdl v2; make_Sdl(&v2, 318); struct Sffff v3; make_Sffff(&v3, 146); struct Siiff v4; make_Siiff(&v4, 169); union Ud v5; make_Ud(&v5, 489); struct Sld v6; make_Sld(&v6, 711); struct Sl v7; make_Sl(&v7, 562); double v8; make_db(&v8, 910); signed char v9; make_sc(&v9, 509); struct Sll v10; make_Sll(&v10, 996); struct Slll v11; make_Slll(&v11, 338); struct Sifd r = c_16(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_Sifd(&r); }
void b_17(void) { int v0; make_si(&v0, 637); struct Sxxxx v1; make_Sxxxx(&v1, 218); float v2; make_fl(&v2, 44); struct Sf v3; make_Sf(&v3, 568); union Und v4; make_Und(&v4, 110); struct Siiff v5; make_Siiff(&v5, 676); long v6; make_sl(&v6, 388); double v7; make_db(&v7, 763); union Uf v8; make_Uf(&v8, 73); long v9; make_sl(&v9, 286); struct Sccc v10; make_Sccc(&v10, 58); struct Sdd v11; make_Sdd(&v11, 584); union Uaf (*volatile f)(int, struct Sxxxx, float, struct Sf, union Und, struct Siiff, long, double, union Uf, long, struct Sccc, struct Sdd) = c_17; union Uaf r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_Uaf(&r); }
void b_18(void) { double v0; make_db(&v0, 36); union Uaf v1; make_Uaf(&v1, 93); struct Sfi v2; make_Sfi(&v2, 884); float v3; make_fl(&v3, 127); int v4; make_si(&v4, 518); float v5; make_fl(&v5, 608); struct Sxxxx v6; make_Sxxxx(&v6, 464); double v7; make_db(&v7, 244); union Uti v8; make_Uti(&v8, 399); struct Sdddd v9; make_Sdddd(&v9, 897); struct Sxl v10; make_Sxl(&v10, 473); struct Sld v11; make_Sld(&v11, 491); __int128 v12; make_ti(&v12, 986); long v13; make_sl(&v13, 331); unsigned short v14; make_us(&v14, 110); _Complex float v15; make_cf(&v15, 815); struct Sx r = c_18(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15); show_Sx(&r); }
void b_19(void) { double v0; make_db(&v0, 387); union Uf v1; make_Uf(&v1, 139); struct Sddd v2; make_Sddd(&v2, 740); __int128 (*volatile f)(double, union Uf, struct Sddd) = c_19; __int128 r = f(v0, v1, v2); show_ti(&r); }
void b_20(void) { struct Sdddd v0; make_Sdddd(&v0, 64); union Und v1; make_Und(&v1, 99); struct Sdd v2; make_Sdd(&v2, 37); int v3; make_si(&v3, 33); union Ual v4; make_Ual(&v4, 190); double v5; make_db(&v5, 207); double v6; make_db(&v6, 200); int r = c_20(20, v0, v1, v2, v3, v4, v5, v6); show_si(&r); }
void b_21(void) { signed char v0; make_sc(&v0, 669); __int128 v1; make_ti(&v1, 162); union Uaf v2; make_Uaf(&v2, 72); union Uf v3; make_Uf(&v3, 383); _Complex long double v4; make_cl(&v4, 889); struct Sfff v5; make_Sfff(&v5, 394); double v6; make_db(&v6, 889); int (*volatile f)(int, signed char, ...) = c_21; int r = f(21, v0, v1, v2, v3, v4, v5, v6); show_si(&r); }
void b_22(void) { struct Sddd v0; make_Sddd(&v0, 352); int v1; make_si(&v1, 946); union Ud v2; make_Ud(&v2, 770); int r = c_22(22, v0, v1, v2); show_si(&r); }
void b_23(void) { int v0; make_si(&v0, 933); struct Sff v1; make_Sff(&v1, 996); struct Sddddd v2; make_Sddddd(&v2, 723); char * v3; make_pt(&v3, 372); struct Sdddd v4; make_Sdddd(&v4, 696); _Complex long double v5; make_cl(&v5, 319); struct Sff v6; make_Sff(&v6, 188); long double v7; make_ld(&v7, 479); union Ual v8; make_Ual(&v8, 370); int v9; make_si(&v9, 289); struct Sl v10; make_Sl(&v10, 68); struct Sccc v11; make_Sccc(&v11, 749); struct Sddd v12; make_Sddd(&v12, 735); struct Scd v13; make_Scd(&v13, 479); int (*volatile f)(int, ...) = c_23; int r = f(23, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13); show_si(&r); }
void b_24(void) { unsigned v0; make_ui(&v0, 531); struct Sdddd v1; make_Sdddd(&v1, 578); struct Sdl v2; make_Sdl(&v2, 358); int v3; make_si(&v3, 962); struct Sx v4; make_Sx(&v4, 96); union Ual v5; make_Ual(&v5, 733); int r = c_24(24, v0, v1, v2, v3, v4, v5); show_si(&r); }
void b_25(void) { int v0; make_si(&v0, 800); float v1; make_fl(&v1, 61); struct Sfi v2; make_Sfi(&v2, 49); int (*volatile f)(int, int, float, ...) = c_25; int r = f(25, v0, v1, v2); show_si(&r); }
void b_26(void) { long double v0; make_ld(&v0, 199); int v1; make_si(&v1, 183); union Und v2; make_Und(&v2, 712); int r = c_26(26, v0, v1, v2); show_si(&r); }
void b_27(void) { long double v0; make_ld(&v0, 366); union Uaf v1; make_Uaf(&v1, 498); struct Sxx v2; make_Sxx(&v2, 433); long v3; make_sl(&v3, 585); union Ual v4; make_Ual(&v4, 786); char * v5; make_pt(&v5, 385); unsigned v6; make_ui(&v6, 534); struct Sl v7; make_Sl(&v7, 640); struct Scd v8; make_Scd(&v8, 135); struct Sdl v9; make_Sdl(&v9, 743); int (*volatile f)(int, ...) = c_27; int r = f(27, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9); show_si(&r); }
void b_28(void) { _Complex long double v0; make_cl(&v0, 790); long v1; make_sl(&v1, 269); int r = c_28(28, v0, v1); show_si(&r); }
void b_29(void) { long v0; make_sl(&v0, 292); long v1; make_sl(&v1, 903); long double v2; make_ld(&v2, 382); long v3; make_sl(&v3, 906); struct Sdl v4; make_Sdl(&v4, 100); struct Sd v5; make_Sd(&v5, 73); long double v6; make_ld(&v6, 430); unsigned v7; make_ui(&v7, 787); struct Sfl v8; make_Sfl(&v8, 321); int v9; make_si(&v9, 388); double v10; make_db(&v10, 770); int (*volatile f)(int, long, ...) = c_29; int r = f(29, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10); show_si(&r); }
void b_30(void) { long v0; make_sl(&v0, 718); struct Sffff v1; make_Sffff(&v1, 437); struct Sl v2; make_Sl(&v2, 274); int r = c_30(30, v0, v1, v2); show_si(&r); }
void b_31(void) { struct Sifd v0; make_Sifd(&v0, 292); long double v1; make_ld(&v1, 34); char * v2; make_pt(&v2, 65); long double v3; make_ld(&v3, 555); struct Siiff v4; make_Siiff(&v4, 782); int (*volatile f)(int, struct Sifd, long double, ...) = c_31; int r = f(31, v0, v1, v2, v3, v4); show_si(&r); }
void b_32(void) { struct Sxxxx v0; make_Sxxxx(&v0, 264); struct Sdl v1; make_Sdl(&v1, 972); int r = c_32(32, v0, v1); show_si(&r); }
void b_33(void) { struct Slll v0; make_Slll(&v0, 206); long v1; make_sl(&v1, 338); int (*volatile f)(int, ...) = c_33; int r = f(33, v0, v1); show_si(&r); }
