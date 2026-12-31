/* Our own writing: test/core/native-obj/hosted/calls.py 3 16 10.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: aggr-integer
 * nobj-mutant: aggr-split
 * nobj-mutant: aggr-pair
 * nobj-mutant: float-as-double
 * nobj-mutant: call-al
 * nobj-mutant: va-floats
 * nobj-mutant: va-first
 * nobj-mutant: va-float-step
 * nobj-mutant: va-stack
 * nobj-mutant: va-save
 * nobj-mutant-arm64: aggr-split
 * nobj-mutant-arm64: aggr-pair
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
union Ud { double a; long b; };
union Uf { float a; int b; };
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
void make_Ud(union Ud *p, int k); void show_Ud(const union Ud *p);
void make_Uf(union Uf *p, int k); void show_Uf(const union Uf *p);
struct Sll a_0(long, long, long, long, long, struct Sll, int, double);
struct Sll c_0(long, long, long, long, long, struct Sll, int, double);
void b_0(void);
struct Sdd a_1(double, double, double, double, double, double, double, struct Sdd, float, int);
struct Sdd c_1(double, double, double, double, double, double, double, struct Sdd, float, int);
void b_1(void);
struct Sld a_2(int, int, int, int, int, __int128, struct Sld, long);
struct Sld c_2(int, int, int, int, int, __int128, struct Sld, long);
void b_2(void);
struct Sffff a_3(double, double, double, double, double, double, double, struct Sffff, long, long, long, long, long, struct Sdl, struct Sll);
struct Sffff c_3(double, double, double, double, double, double, double, struct Sffff, long, long, long, long, long, struct Sdl, struct Sll);
void b_3(void);
long double a_4(struct Sff, float, struct Sdd, struct Sdl, struct Sffi, unsigned short);
long double c_4(struct Sff, float, struct Sdd, struct Sdl, struct Sffi, unsigned short);
void b_4(void);
struct Sffff a_5(float, _Bool);
struct Sffff c_5(float, _Bool);
void b_5(void);
int a_6(int, struct Sccc);
int c_6(int, struct Sccc);
void b_6(void);
struct Sdl a_7(double, struct Sffff, int, struct Sff);
struct Sdl c_7(double, struct Sffff, int, struct Sff);
void b_7(void);
struct Sdl a_8(_Complex float, struct Sffi, struct Sll, _Bool, struct Sccc, struct Sddd, struct Sfi, struct Sdd, float, double, _Bool, int, struct Sdl, float, struct Scd, int);
struct Sdl c_8(_Complex float, struct Sffi, struct Sll, _Bool, struct Sccc, struct Sddd, struct Sfi, struct Sdd, float, double, _Bool, int, struct Sdl, float, struct Scd, int);
void b_8(void);
struct Sld a_9(long);
struct Sld c_9(long);
void b_9(void);
struct Sffff a_10(float, struct Sld, _Complex float);
struct Sffff c_10(float, struct Sld, _Complex float);
void b_10(void);
union Ud a_11(double, double, double, struct Sfi, struct Sdl, double, unsigned long, double, unsigned, struct Sld, struct Sx, long double);
union Ud c_11(double, double, double, struct Sfi, struct Sdl, double, unsigned long, double, unsigned, struct Sld, struct Sx, long double);
void b_11(void);
char * a_12(_Complex float, struct Sfl, struct Sll);
char * c_12(_Complex float, struct Sfl, struct Sll);
void b_12(void);
struct Sfl a_13(struct Sccc);
struct Sfl c_13(struct Sccc);
void b_13(void);
void a_14(long, unsigned short, struct Sddd, unsigned, struct Sddd, struct Sifd, struct Sddd, struct Sffi, struct Sdl);
void c_14(long, unsigned short, struct Sddd, unsigned, struct Sddd, struct Sifd, struct Sddd, struct Sffi, struct Sdl);
void b_14(void);
struct Sfi a_15(float, struct Sdl, struct Sffi, struct Sld, union Ud, long double, char *, struct Sll, struct Sddd);
struct Sfi c_15(float, struct Sdl, struct Sffi, struct Sld, union Ud, long double, char *, struct Sll, struct Sddd);
void b_15(void);
int a_16(int, struct Sccc, struct Sl, ...);
int c_16(int, struct Sccc, struct Sl, ...);
void b_16(void);
int a_17(int, struct Sdd, ...);
int c_17(int, struct Sdd, ...);
void b_17(void);
int a_18(int, unsigned short, union Uf, int, struct Sffi, struct Sf, ...);
int c_18(int, unsigned short, union Uf, int, struct Sffi, struct Sf, ...);
void b_18(void);
int a_19(int, ...);
int c_19(int, ...);
void b_19(void);
int a_20(int, ...);
int c_20(int, ...);
void b_20(void);
int a_21(int, struct Sddd, ...);
int c_21(int, struct Sddd, ...);
void b_21(void);
int a_22(int, ...);
int c_22(int, ...);
void b_22(void);
int a_23(int, unsigned, ...);
int c_23(int, unsigned, ...);
void b_23(void);
int a_24(int, struct Sd, ...);
int c_24(int, struct Sd, ...);
void b_24(void);
int a_25(int, struct Sld, unsigned, struct Sdd, double, struct Sx, ...);
int c_25(int, struct Sld, unsigned, struct Sdd, double, struct Sx, ...);
void b_25(void);
struct Sll a_0(long p0, long p1, long p2, long p3, long p4, struct Sll p5, int p6, double p7) { show_sl(&p0); show_sl(&p1); show_sl(&p2); show_sl(&p3); show_sl(&p4); show_Sll(&p5); show_si(&p6); show_db(&p7); struct Sll r; make_Sll(&r, 687); return r; }
struct Sdd a_1(double p0, double p1, double p2, double p3, double p4, double p5, double p6, struct Sdd p7, float p8, int p9) { show_db(&p0); show_db(&p1); show_db(&p2); show_db(&p3); show_db(&p4); show_db(&p5); show_db(&p6); show_Sdd(&p7); show_fl(&p8); show_si(&p9); struct Sdd r; make_Sdd(&r, 308); return r; }
struct Sld a_2(int p0, int p1, int p2, int p3, int p4, __int128 p5, struct Sld p6, long p7) { show_si(&p0); show_si(&p1); show_si(&p2); show_si(&p3); show_si(&p4); show_ti(&p5); show_Sld(&p6); show_sl(&p7); struct Sld r; make_Sld(&r, 127); return r; }
struct Sffff a_3(double p0, double p1, double p2, double p3, double p4, double p5, double p6, struct Sffff p7, long p8, long p9, long p10, long p11, long p12, struct Sdl p13, struct Sll p14) { show_db(&p0); show_db(&p1); show_db(&p2); show_db(&p3); show_db(&p4); show_db(&p5); show_db(&p6); show_Sffff(&p7); show_sl(&p8); show_sl(&p9); show_sl(&p10); show_sl(&p11); show_sl(&p12); show_Sdl(&p13); show_Sll(&p14); struct Sffff r; make_Sffff(&r, 890); return r; }
long double a_4(struct Sff p0, float p1, struct Sdd p2, struct Sdl p3, struct Sffi p4, unsigned short p5) { show_Sff(&p0); show_fl(&p1); show_Sdd(&p2); show_Sdl(&p3); show_Sffi(&p4); show_us(&p5); long double r; make_ld(&r, 378); return r; }
struct Sffff a_5(float p0, _Bool p1) { show_fl(&p0); show_bo(&p1); struct Sffff r; make_Sffff(&r, 823); return r; }
int a_6(int p0, struct Sccc p1) { show_si(&p0); show_Sccc(&p1); int r; make_si(&r, 223); return r; }
struct Sdl a_7(double p0, struct Sffff p1, int p2, struct Sff p3) { show_db(&p0); show_Sffff(&p1); show_si(&p2); show_Sff(&p3); struct Sdl r; make_Sdl(&r, 603); return r; }
struct Sdl a_8(_Complex float p0, struct Sffi p1, struct Sll p2, _Bool p3, struct Sccc p4, struct Sddd p5, struct Sfi p6, struct Sdd p7, float p8, double p9, _Bool p10, int p11, struct Sdl p12, float p13, struct Scd p14, int p15) { show_cf(&p0); show_Sffi(&p1); show_Sll(&p2); show_bo(&p3); show_Sccc(&p4); show_Sddd(&p5); show_Sfi(&p6); show_Sdd(&p7); show_fl(&p8); show_db(&p9); show_bo(&p10); show_si(&p11); show_Sdl(&p12); show_fl(&p13); show_Scd(&p14); show_si(&p15); struct Sdl r; make_Sdl(&r, 925); return r; }
struct Sld a_9(long p0) { show_sl(&p0); struct Sld r; make_Sld(&r, 810); return r; }
struct Sffff a_10(float p0, struct Sld p1, _Complex float p2) { show_fl(&p0); show_Sld(&p1); show_cf(&p2); struct Sffff r; make_Sffff(&r, 484); return r; }
union Ud a_11(double p0, double p1, double p2, struct Sfi p3, struct Sdl p4, double p5, unsigned long p6, double p7, unsigned p8, struct Sld p9, struct Sx p10, long double p11) { show_db(&p0); show_db(&p1); show_db(&p2); show_Sfi(&p3); show_Sdl(&p4); show_db(&p5); show_ul(&p6); show_db(&p7); show_ui(&p8); show_Sld(&p9); show_Sx(&p10); show_ld(&p11); union Ud r; make_Ud(&r, 81); return r; }
char * a_12(_Complex float p0, struct Sfl p1, struct Sll p2) { show_cf(&p0); show_Sfl(&p1); show_Sll(&p2); char * r; make_pt(&r, 383); return r; }
struct Sfl a_13(struct Sccc p0) { show_Sccc(&p0); struct Sfl r; make_Sfl(&r, 577); return r; }
void a_14(long p0, unsigned short p1, struct Sddd p2, unsigned p3, struct Sddd p4, struct Sifd p5, struct Sddd p6, struct Sffi p7, struct Sdl p8) { show_sl(&p0); show_us(&p1); show_Sddd(&p2); show_ui(&p3); show_Sddd(&p4); show_Sifd(&p5); show_Sddd(&p6); show_Sffi(&p7); show_Sdl(&p8); }
struct Sfi a_15(float p0, struct Sdl p1, struct Sffi p2, struct Sld p3, union Ud p4, long double p5, char * p6, struct Sll p7, struct Sddd p8) { show_fl(&p0); show_Sdl(&p1); show_Sffi(&p2); show_Sld(&p3); show_Ud(&p4); show_ld(&p5); show_pt(&p6); show_Sll(&p7); show_Sddd(&p8); struct Sfi r; make_Sfi(&r, 990); return r; }
int a_16(int n, struct Sccc p0, struct Sl p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_Sccc(&p0); show_Sl(&p1); { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Sfi x = __builtin_va_arg(l, struct Sfi); show_Sfi(&x); } __builtin_va_copy(m, l); { struct Sfl x = __builtin_va_arg(l, struct Sfl); show_Sfl(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Siiff x = __builtin_va_arg(l, struct Siiff); show_Siiff(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } { struct Sfl x = __builtin_va_arg(m, struct Sfl); show_Sfl(&x); } __builtin_va_end(l); return n + 12; }
int a_17(int n, struct Sdd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sdd(&p0); { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Sccc x = __builtin_va_arg(l, struct Sccc); show_Sccc(&x); } __builtin_va_end(l); return n + 3; }
int a_18(int n, unsigned short p0, union Uf p1, int p2, struct Sffi p3, struct Sf p4, ...) { __builtin_va_list l, m; __builtin_va_start(l, p4); show_us(&p0); show_Uf(&p1); show_si(&p2); show_Sffi(&p3); show_Sf(&p4); { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } __builtin_va_end(l); return n + 6; }
int a_19(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Scd x = __builtin_va_arg(l, struct Scd); show_Scd(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } __builtin_va_end(l); return n + 2; }
int a_20(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { long x = __builtin_va_arg(l, long); show_sl(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } __builtin_va_copy(m, l); { unsigned long x = __builtin_va_arg(l, unsigned long); show_ul(&x); } { unsigned long x = __builtin_va_arg(m, unsigned long); show_ul(&x); } __builtin_va_end(l); return n + 3; }
int a_21(int n, struct Sddd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sddd(&p0); { int x = __builtin_va_arg(l, int); show_si(&x); } { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } __builtin_va_copy(m, l); { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } { struct Sf x = __builtin_va_arg(m, struct Sf); show_Sf(&x); } __builtin_va_end(l); return n + 4; }
int a_22(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } __builtin_va_end(l); return n + 2; }
int a_23(int n, unsigned p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_ui(&p0); { unsigned x = __builtin_va_arg(l, unsigned); show_ui(&x); } { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } __builtin_va_copy(m, l); { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Sdd x = __builtin_va_arg(m, struct Sdd); show_Sdd(&x); } __builtin_va_end(l); return n + 4; }
int a_24(int n, struct Sd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sd(&p0); { struct Sx x = __builtin_va_arg(l, struct Sx); show_Sx(&x); } { struct Sx x = __builtin_va_arg(l, struct Sx); show_Sx(&x); } __builtin_va_copy(m, l); { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Sffi x = __builtin_va_arg(m, struct Sffi); show_Sffi(&x); } __builtin_va_end(l); return n + 4; }
int a_25(int n, struct Sld p0, unsigned p1, struct Sdd p2, double p3, struct Sx p4, ...) { __builtin_va_list l, m; __builtin_va_start(l, p4); show_Sld(&p0); show_ui(&p1); show_Sdd(&p2); show_db(&p3); show_Sx(&p4); { struct Sd x = __builtin_va_arg(l, struct Sd); show_Sd(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } __builtin_va_copy(m, l); { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sd x = __builtin_va_arg(l, struct Sd); show_Sd(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { __int128 x = __builtin_va_arg(l, __int128); show_ti(&x); } { struct Sll x = __builtin_va_arg(l, struct Sll); show_Sll(&x); } { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } { struct Sll x = __builtin_va_arg(l, struct Sll); show_Sll(&x); } { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Slll x = __builtin_va_arg(m, struct Slll); show_Slll(&x); } __builtin_va_end(l); return n + 19; }
void b_0(void) { long v0; make_sl(&v0, 65); long v1; make_sl(&v1, 163); long v2; make_sl(&v2, 776); long v3; make_sl(&v3, 980); long v4; make_sl(&v4, 605); struct Sll v5; make_Sll(&v5, 43); int v6; make_si(&v6, 308); double v7; make_db(&v7, 798); struct Sll r = c_0(v0, v1, v2, v3, v4, v5, v6, v7); show_Sll(&r); }
void b_1(void) { double v0; make_db(&v0, 519); double v1; make_db(&v1, 853); double v2; make_db(&v2, 395); double v3; make_db(&v3, 587); double v4; make_db(&v4, 359); double v5; make_db(&v5, 546); double v6; make_db(&v6, 599); struct Sdd v7; make_Sdd(&v7, 417); float v8; make_fl(&v8, 598); int v9; make_si(&v9, 237); struct Sdd (*volatile f)(double, double, double, double, double, double, double, struct Sdd, float, int) = c_1; struct Sdd r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9); show_Sdd(&r); }
void b_2(void) { int v0; make_si(&v0, 493); int v1; make_si(&v1, 874); int v2; make_si(&v2, 654); int v3; make_si(&v3, 495); int v4; make_si(&v4, 90); __int128 v5; make_ti(&v5, 352); struct Sld v6; make_Sld(&v6, 819); long v7; make_sl(&v7, 68); struct Sld r = c_2(v0, v1, v2, v3, v4, v5, v6, v7); show_Sld(&r); }
void b_3(void) { double v0; make_db(&v0, 395); double v1; make_db(&v1, 659); double v2; make_db(&v2, 887); double v3; make_db(&v3, 609); double v4; make_db(&v4, 697); double v5; make_db(&v5, 572); double v6; make_db(&v6, 105); struct Sffff v7; make_Sffff(&v7, 635); long v8; make_sl(&v8, 996); long v9; make_sl(&v9, 963); long v10; make_sl(&v10, 830); long v11; make_sl(&v11, 519); long v12; make_sl(&v12, 277); struct Sdl v13; make_Sdl(&v13, 441); struct Sll v14; make_Sll(&v14, 649); struct Sffff (*volatile f)(double, double, double, double, double, double, double, struct Sffff, long, long, long, long, long, struct Sdl, struct Sll) = c_3; struct Sffff r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14); show_Sffff(&r); }
void b_4(void) { struct Sff v0; make_Sff(&v0, 643); float v1; make_fl(&v1, 467); struct Sdd v2; make_Sdd(&v2, 305); struct Sdl v3; make_Sdl(&v3, 606); struct Sffi v4; make_Sffi(&v4, 615); unsigned short v5; make_us(&v5, 327); long double r = c_4(v0, v1, v2, v3, v4, v5); show_ld(&r); }
void b_5(void) { float v0; make_fl(&v0, 244); _Bool v1; make_bo(&v1, 335); struct Sffff (*volatile f)(float, _Bool) = c_5; struct Sffff r = f(v0, v1); show_Sffff(&r); }
void b_6(void) { int v0; make_si(&v0, 582); struct Sccc v1; make_Sccc(&v1, 461); int r = c_6(v0, v1); show_si(&r); }
void b_7(void) { double v0; make_db(&v0, 431); struct Sffff v1; make_Sffff(&v1, 298); int v2; make_si(&v2, 530); struct Sff v3; make_Sff(&v3, 812); struct Sdl (*volatile f)(double, struct Sffff, int, struct Sff) = c_7; struct Sdl r = f(v0, v1, v2, v3); show_Sdl(&r); }
void b_8(void) { _Complex float v0; make_cf(&v0, 710); struct Sffi v1; make_Sffi(&v1, 524); struct Sll v2; make_Sll(&v2, 946); _Bool v3; make_bo(&v3, 203); struct Sccc v4; make_Sccc(&v4, 918); struct Sddd v5; make_Sddd(&v5, 904); struct Sfi v6; make_Sfi(&v6, 921); struct Sdd v7; make_Sdd(&v7, 440); float v8; make_fl(&v8, 590); double v9; make_db(&v9, 50); _Bool v10; make_bo(&v10, 13); int v11; make_si(&v11, 492); struct Sdl v12; make_Sdl(&v12, 763); float v13; make_fl(&v13, 123); struct Scd v14; make_Scd(&v14, 175); int v15; make_si(&v15, 515); struct Sdl r = c_8(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15); show_Sdl(&r); }
void b_9(void) { long v0; make_sl(&v0, 943); struct Sld (*volatile f)(long) = c_9; struct Sld r = f(v0); show_Sld(&r); }
void b_10(void) { float v0; make_fl(&v0, 795); struct Sld v1; make_Sld(&v1, 839); _Complex float v2; make_cf(&v2, 1); struct Sffff r = c_10(v0, v1, v2); show_Sffff(&r); }
void b_11(void) { double v0; make_db(&v0, 182); double v1; make_db(&v1, 43); double v2; make_db(&v2, 382); struct Sfi v3; make_Sfi(&v3, 471); struct Sdl v4; make_Sdl(&v4, 618); double v5; make_db(&v5, 665); unsigned long v6; make_ul(&v6, 801); double v7; make_db(&v7, 554); unsigned v8; make_ui(&v8, 389); struct Sld v9; make_Sld(&v9, 651); struct Sx v10; make_Sx(&v10, 820); long double v11; make_ld(&v11, 44); union Ud (*volatile f)(double, double, double, struct Sfi, struct Sdl, double, unsigned long, double, unsigned, struct Sld, struct Sx, long double) = c_11; union Ud r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_Ud(&r); }
void b_12(void) { _Complex float v0; make_cf(&v0, 919); struct Sfl v1; make_Sfl(&v1, 572); struct Sll v2; make_Sll(&v2, 809); char * r = c_12(v0, v1, v2); show_pt(&r); }
void b_13(void) { struct Sccc v0; make_Sccc(&v0, 105); struct Sfl (*volatile f)(struct Sccc) = c_13; struct Sfl r = f(v0); show_Sfl(&r); }
void b_14(void) { long v0; make_sl(&v0, 817); unsigned short v1; make_us(&v1, 90); struct Sddd v2; make_Sddd(&v2, 37); unsigned v3; make_ui(&v3, 785); struct Sddd v4; make_Sddd(&v4, 577); struct Sifd v5; make_Sifd(&v5, 523); struct Sddd v6; make_Sddd(&v6, 541); struct Sffi v7; make_Sffi(&v7, 732); struct Sdl v8; make_Sdl(&v8, 244); c_14(v0, v1, v2, v3, v4, v5, v6, v7, v8); }
void b_15(void) { float v0; make_fl(&v0, 425); struct Sdl v1; make_Sdl(&v1, 707); struct Sffi v2; make_Sffi(&v2, 582); struct Sld v3; make_Sld(&v3, 774); union Ud v4; make_Ud(&v4, 593); long double v5; make_ld(&v5, 690); char * v6; make_pt(&v6, 946); struct Sll v7; make_Sll(&v7, 529); struct Sddd v8; make_Sddd(&v8, 702); struct Sfi (*volatile f)(float, struct Sdl, struct Sffi, struct Sld, union Ud, long double, char *, struct Sll, struct Sddd) = c_15; struct Sfi r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8); show_Sfi(&r); }
void b_16(void) { struct Sccc v0; make_Sccc(&v0, 798); struct Sl v1; make_Sl(&v1, 302); struct Sffi v2; make_Sffi(&v2, 687); struct Sfi v3; make_Sfi(&v3, 722); struct Sfl v4; make_Sfl(&v4, 875); long v5; make_sl(&v5, 423); struct Sf v6; make_Sf(&v6, 609); long v7; make_sl(&v7, 874); struct Sdl v8; make_Sdl(&v8, 598); struct Sffi v9; make_Sffi(&v9, 598); struct Siiff v10; make_Siiff(&v10, 273); struct Sff v11; make_Sff(&v11, 910); int r = c_16(16, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_si(&r); }
void b_17(void) { struct Sdd v0; make_Sdd(&v0, 718); struct Sdd v1; make_Sdd(&v1, 613); struct Sccc v2; make_Sccc(&v2, 210); int (*volatile f)(int, struct Sdd, ...) = c_17; int r = f(17, v0, v1, v2); show_si(&r); }
void b_18(void) { unsigned short v0; make_us(&v0, 235); union Uf v1; make_Uf(&v1, 912); int v2; make_si(&v2, 240); struct Sffi v3; make_Sffi(&v3, 663); struct Sf v4; make_Sf(&v4, 734); struct Sld v5; make_Sld(&v5, 795); int r = c_18(18, v0, v1, v2, v3, v4, v5); show_si(&r); }
void b_19(void) { struct Scd v0; make_Scd(&v0, 636); long v1; make_sl(&v1, 721); int (*volatile f)(int, ...) = c_19; int r = f(19, v0, v1); show_si(&r); }
void b_20(void) { long v0; make_sl(&v0, 93); int v1; make_si(&v1, 746); unsigned long v2; make_ul(&v2, 818); int r = c_20(20, v0, v1, v2); show_si(&r); }
void b_21(void) { struct Sddd v0; make_Sddd(&v0, 344); int v1; make_si(&v1, 7); struct Sld v2; make_Sld(&v2, 30); struct Sf v3; make_Sf(&v3, 342); int (*volatile f)(int, struct Sddd, ...) = c_21; int r = f(21, v0, v1, v2, v3); show_si(&r); }
void b_22(void) { struct Slll v0; make_Slll(&v0, 501); struct Sf v1; make_Sf(&v1, 400); int r = c_22(22, v0, v1); show_si(&r); }
void b_23(void) { unsigned v0; make_ui(&v0, 540); unsigned v1; make_ui(&v1, 930); struct Sdd v2; make_Sdd(&v2, 256); struct Sdd v3; make_Sdd(&v3, 99); int (*volatile f)(int, unsigned, ...) = c_23; int r = f(23, v0, v1, v2, v3); show_si(&r); }
void b_24(void) { struct Sd v0; make_Sd(&v0, 836); struct Sx v1; make_Sx(&v1, 271); struct Sx v2; make_Sx(&v2, 109); struct Sffi v3; make_Sffi(&v3, 772); int r = c_24(24, v0, v1, v2, v3); show_si(&r); }
void b_25(void) { struct Sld v0; make_Sld(&v0, 307); unsigned v1; make_ui(&v1, 663); struct Sdd v2; make_Sdd(&v2, 191); double v3; make_db(&v3, 468); struct Sx v4; make_Sx(&v4, 493); struct Sd v5; make_Sd(&v5, 319); struct Sf v6; make_Sf(&v6, 800); struct Slll v7; make_Slll(&v7, 180); struct Sd v8; make_Sd(&v8, 722); long v9; make_sl(&v9, 70); __int128 v10; make_ti(&v10, 109); struct Sll v11; make_Sll(&v11, 733); struct Sld v12; make_Sld(&v12, 185); long v13; make_sl(&v13, 772); struct Sff v14; make_Sff(&v14, 567); struct Sll v15; make_Sll(&v15, 556); struct Slll v16; make_Slll(&v16, 589); struct Slll v17; make_Slll(&v17, 757); struct Sdd v18; make_Sdd(&v18, 401); int (*volatile f)(int, struct Sld, unsigned, struct Sdd, double, struct Sx, ...) = c_25; int r = f(25, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18); show_si(&r); }
