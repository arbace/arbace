/* Our own writing: the other side of hosted-calls.c, by the same program. */
#include <stdio.h>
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
void make_sc(signed char *p, int k) { *p = k * 7919L - 3000000; }
void make_us(unsigned short *p, int k) { *p = k * 7919L - 3000000; }
void make_si(int *p, int k) { *p = k * 7919L - 3000000; }
void make_ui(unsigned *p, int k) { *p = k * 7919L - 3000000; }
void make_sl(long *p, int k) { *p = k * 7919L - 3000000; }
void make_ul(unsigned long *p, int k) { *p = k * 7919L - 3000000; }
void make_bo(_Bool *p, int k) { *p = k & 1; }
void make_pt(char **p, int k) { *p = (char *) (k * 4097L); }
void make_fl(float *p, int k) { *p = (float) ((k * 37 - 9000) / 8.0f); }
void make_db(double *p, int k) { *p = (k * 1234567 - 400000000) / 1024.0; }
void make_ld(long double *p, int k) { *p = (k * 1234567 - 400000000) / 3.0L; }
void make_cf(_Complex float *p, int k) { *p = __builtin_complex(k / 4.0f, -k / 2.0f); }
void make_cd(_Complex double *p, int k) { *p = __builtin_complex(k / 5.0, -k / 7.0); }
void make_ti(__int128 *p, int k) { *p = ((__int128) (k * 77L - 30000) << 60) + k; }
void make_Sdd(struct Sdd *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sld(struct Sld *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sdl(struct Sdl *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sff(struct Sff *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sfff(struct Sfff *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Sfi(struct Sfi *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sifd(struct Sifd *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Slll(struct Slll *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Sx(struct Sx *p, int k) { p->a = k * 3 / 2.0 + 0; }
void make_Sccc(struct Sccc *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Sd(struct Sd *p, int k) { p->a = k * 3 / 2.0 + 0; }
void make_Sf(struct Sf *p, int k) { p->a = k * 3 / 2.0 + 0; }
void make_Scd(struct Scd *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sffff(struct Sffff *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; p->d = k * 6 / 2.0 + 3; }
void make_Sddd(struct Sddd *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Siiff(struct Siiff *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; p->d = k * 6 / 2.0 + 3; }
void make_Sfl(struct Sfl *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sl(struct Sl *p, int k) { p->a = k * 3 / 2.0 + 0; }
void make_Sll(struct Sll *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; }
void make_Sffi(struct Sffi *p, int k) { p->a = k * 3 / 2.0 + 0; p->b = k * 4 / 2.0 + 1; p->c = k * 5 / 2.0 + 2; }
void make_Ud(union Ud *p, int k) { p->a = k * 3 / 2.0 + 0; }
void make_Uf(union Uf *p, int k) { p->a = k * 3 / 2.0 + 0; }
void show_sc(const signed char *p) { printf(" sc=%ld", (long) *p); }
void show_us(const unsigned short *p) { printf(" us=%ld", (long) *p); }
void show_si(const int *p) { printf(" si=%ld", (long) *p); }
void show_ui(const unsigned *p) { printf(" ui=%ld", (long) *p); }
void show_sl(const long *p) { printf(" sl=%ld", (long) *p); }
void show_ul(const unsigned long *p) { printf(" ul=%ld", (long) *p); }
void show_bo(const _Bool *p) { printf(" bo=%ld", (long) *p); }
void show_pt(char *const *p) { printf(" pt=%p", *p); }
void show_fl(const float *p) { printf(" fl=%a", (double) *p); }
void show_db(const double *p) { printf(" db=%a", *p); }
void show_ld(const long double *p) { printf(" ld=%La", *p); }
void show_cf(const _Complex float *p) { printf(" cf=%a,%a", (double) __real__ *p, (double) __imag__ *p); }
void show_cd(const _Complex double *p) { printf(" cd=%a,%a", __real__ *p, __imag__ *p); }
void show_ti(const __int128 *p) { printf(" ti=%lx:%lx", (long) (*p >> 64), (long) *p); }
void show_Sdd(const struct Sdd *p) { printf(" Sdd=%La %La", (long double) p->a, (long double) p->b); }
void show_Sld(const struct Sld *p) { printf(" Sld=%La %La", (long double) p->a, (long double) p->b); }
void show_Sdl(const struct Sdl *p) { printf(" Sdl=%La %La", (long double) p->a, (long double) p->b); }
void show_Sff(const struct Sff *p) { printf(" Sff=%La %La", (long double) p->a, (long double) p->b); }
void show_Sfff(const struct Sfff *p) { printf(" Sfff=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Sfi(const struct Sfi *p) { printf(" Sfi=%La %La", (long double) p->a, (long double) p->b); }
void show_Sifd(const struct Sifd *p) { printf(" Sifd=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Slll(const struct Slll *p) { printf(" Slll=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Sx(const struct Sx *p) { printf(" Sx=%La", (long double) p->a); }
void show_Sccc(const struct Sccc *p) { printf(" Sccc=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Sd(const struct Sd *p) { printf(" Sd=%La", (long double) p->a); }
void show_Sf(const struct Sf *p) { printf(" Sf=%La", (long double) p->a); }
void show_Scd(const struct Scd *p) { printf(" Scd=%La %La", (long double) p->a, (long double) p->b); }
void show_Sffff(const struct Sffff *p) { printf(" Sffff=%La %La %La %La", (long double) p->a, (long double) p->b, (long double) p->c, (long double) p->d); }
void show_Sddd(const struct Sddd *p) { printf(" Sddd=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Siiff(const struct Siiff *p) { printf(" Siiff=%La %La %La %La", (long double) p->a, (long double) p->b, (long double) p->c, (long double) p->d); }
void show_Sfl(const struct Sfl *p) { printf(" Sfl=%La %La", (long double) p->a, (long double) p->b); }
void show_Sl(const struct Sl *p) { printf(" Sl=%La", (long double) p->a); }
void show_Sll(const struct Sll *p) { printf(" Sll=%La %La", (long double) p->a, (long double) p->b); }
void show_Sffi(const struct Sffi *p) { printf(" Sffi=%La %La %La", (long double) p->a, (long double) p->b, (long double) p->c); }
void show_Ud(const union Ud *p) { printf(" Ud=%La", (long double) p->a); }
void show_Uf(const union Uf *p) { printf(" Uf=%La", (long double) p->a); }
struct Sll c_0(long p0, long p1, long p2, long p3, long p4, struct Sll p5, int p6, double p7) { show_sl(&p0); show_sl(&p1); show_sl(&p2); show_sl(&p3); show_sl(&p4); show_Sll(&p5); show_si(&p6); show_db(&p7); struct Sll r; make_Sll(&r, 795); return r; }
static void m_0(void) { long v0; make_sl(&v0, 31); long v1; make_sl(&v1, 843); long v2; make_sl(&v2, 886); long v3; make_sl(&v3, 275); long v4; make_sl(&v4, 484); struct Sll v5; make_Sll(&v5, 609); int v6; make_si(&v6, 736); double v7; make_db(&v7, 942); struct Sll r = a_0(v0, v1, v2, v3, v4, v5, v6, v7); show_Sll(&r); }
struct Sdd c_1(double p0, double p1, double p2, double p3, double p4, double p5, double p6, struct Sdd p7, float p8, int p9) { show_db(&p0); show_db(&p1); show_db(&p2); show_db(&p3); show_db(&p4); show_db(&p5); show_db(&p6); show_Sdd(&p7); show_fl(&p8); show_si(&p9); struct Sdd r; make_Sdd(&r, 431); return r; }
static void m_1(void) { double v0; make_db(&v0, 925); double v1; make_db(&v1, 344); double v2; make_db(&v2, 698); double v3; make_db(&v3, 937); double v4; make_db(&v4, 951); double v5; make_db(&v5, 29); double v6; make_db(&v6, 876); struct Sdd v7; make_Sdd(&v7, 286); float v8; make_fl(&v8, 620); int v9; make_si(&v9, 687); struct Sdd (*volatile f)(double, double, double, double, double, double, double, struct Sdd, float, int) = a_1; struct Sdd r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9); show_Sdd(&r); }
struct Sld c_2(int p0, int p1, int p2, int p3, int p4, __int128 p5, struct Sld p6, long p7) { show_si(&p0); show_si(&p1); show_si(&p2); show_si(&p3); show_si(&p4); show_ti(&p5); show_Sld(&p6); show_sl(&p7); struct Sld r; make_Sld(&r, 64); return r; }
static void m_2(void) { int v0; make_si(&v0, 420); int v1; make_si(&v1, 918); int v2; make_si(&v2, 154); int v3; make_si(&v3, 20); int v4; make_si(&v4, 300); __int128 v5; make_ti(&v5, 437); struct Sld v6; make_Sld(&v6, 787); long v7; make_sl(&v7, 425); struct Sld r = a_2(v0, v1, v2, v3, v4, v5, v6, v7); show_Sld(&r); }
struct Sffff c_3(double p0, double p1, double p2, double p3, double p4, double p5, double p6, struct Sffff p7, long p8, long p9, long p10, long p11, long p12, struct Sdl p13, struct Sll p14) { show_db(&p0); show_db(&p1); show_db(&p2); show_db(&p3); show_db(&p4); show_db(&p5); show_db(&p6); show_Sffff(&p7); show_sl(&p8); show_sl(&p9); show_sl(&p10); show_sl(&p11); show_sl(&p12); show_Sdl(&p13); show_Sll(&p14); struct Sffff r; make_Sffff(&r, 532); return r; }
static void m_3(void) { double v0; make_db(&v0, 737); double v1; make_db(&v1, 732); double v2; make_db(&v2, 243); double v3; make_db(&v3, 958); double v4; make_db(&v4, 308); double v5; make_db(&v5, 447); double v6; make_db(&v6, 264); struct Sffff v7; make_Sffff(&v7, 533); long v8; make_sl(&v8, 310); long v9; make_sl(&v9, 561); long v10; make_sl(&v10, 347); long v11; make_sl(&v11, 11); long v12; make_sl(&v12, 807); struct Sdl v13; make_Sdl(&v13, 425); struct Sll v14; make_Sll(&v14, 593); struct Sffff (*volatile f)(double, double, double, double, double, double, double, struct Sffff, long, long, long, long, long, struct Sdl, struct Sll) = a_3; struct Sffff r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14); show_Sffff(&r); }
long double c_4(struct Sff p0, float p1, struct Sdd p2, struct Sdl p3, struct Sffi p4, unsigned short p5) { show_Sff(&p0); show_fl(&p1); show_Sdd(&p2); show_Sdl(&p3); show_Sffi(&p4); show_us(&p5); long double r; make_ld(&r, 257); return r; }
static void m_4(void) { struct Sff v0; make_Sff(&v0, 181); float v1; make_fl(&v1, 372); struct Sdd v2; make_Sdd(&v2, 189); struct Sdl v3; make_Sdl(&v3, 320); struct Sffi v4; make_Sffi(&v4, 776); unsigned short v5; make_us(&v5, 378); long double r = a_4(v0, v1, v2, v3, v4, v5); show_ld(&r); }
struct Sffff c_5(float p0, _Bool p1) { show_fl(&p0); show_bo(&p1); struct Sffff r; make_Sffff(&r, 275); return r; }
static void m_5(void) { float v0; make_fl(&v0, 191); _Bool v1; make_bo(&v1, 694); struct Sffff (*volatile f)(float, _Bool) = a_5; struct Sffff r = f(v0, v1); show_Sffff(&r); }
int c_6(int p0, struct Sccc p1) { show_si(&p0); show_Sccc(&p1); int r; make_si(&r, 906); return r; }
static void m_6(void) { int v0; make_si(&v0, 277); struct Sccc v1; make_Sccc(&v1, 230); int r = a_6(v0, v1); show_si(&r); }
struct Sdl c_7(double p0, struct Sffff p1, int p2, struct Sff p3) { show_db(&p0); show_Sffff(&p1); show_si(&p2); show_Sff(&p3); struct Sdl r; make_Sdl(&r, 132); return r; }
static void m_7(void) { double v0; make_db(&v0, 870); struct Sffff v1; make_Sffff(&v1, 277); int v2; make_si(&v2, 475); struct Sff v3; make_Sff(&v3, 354); struct Sdl (*volatile f)(double, struct Sffff, int, struct Sff) = a_7; struct Sdl r = f(v0, v1, v2, v3); show_Sdl(&r); }
struct Sdl c_8(_Complex float p0, struct Sffi p1, struct Sll p2, _Bool p3, struct Sccc p4, struct Sddd p5, struct Sfi p6, struct Sdd p7, float p8, double p9, _Bool p10, int p11, struct Sdl p12, float p13, struct Scd p14, int p15) { show_cf(&p0); show_Sffi(&p1); show_Sll(&p2); show_bo(&p3); show_Sccc(&p4); show_Sddd(&p5); show_Sfi(&p6); show_Sdd(&p7); show_fl(&p8); show_db(&p9); show_bo(&p10); show_si(&p11); show_Sdl(&p12); show_fl(&p13); show_Scd(&p14); show_si(&p15); struct Sdl r; make_Sdl(&r, 822); return r; }
static void m_8(void) { _Complex float v0; make_cf(&v0, 307); struct Sffi v1; make_Sffi(&v1, 244); struct Sll v2; make_Sll(&v2, 678); _Bool v3; make_bo(&v3, 20); struct Sccc v4; make_Sccc(&v4, 537); struct Sddd v5; make_Sddd(&v5, 549); struct Sfi v6; make_Sfi(&v6, 423); struct Sdd v7; make_Sdd(&v7, 54); float v8; make_fl(&v8, 961); double v9; make_db(&v9, 934); _Bool v10; make_bo(&v10, 626); int v11; make_si(&v11, 116); struct Sdl v12; make_Sdl(&v12, 349); float v13; make_fl(&v13, 128); struct Scd v14; make_Scd(&v14, 258); int v15; make_si(&v15, 995); struct Sdl r = a_8(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15); show_Sdl(&r); }
struct Sld c_9(long p0) { show_sl(&p0); struct Sld r; make_Sld(&r, 280); return r; }
static void m_9(void) { long v0; make_sl(&v0, 910); struct Sld (*volatile f)(long) = a_9; struct Sld r = f(v0); show_Sld(&r); }
struct Sffff c_10(float p0, struct Sld p1, _Complex float p2) { show_fl(&p0); show_Sld(&p1); show_cf(&p2); struct Sffff r; make_Sffff(&r, 330); return r; }
static void m_10(void) { float v0; make_fl(&v0, 877); struct Sld v1; make_Sld(&v1, 56); _Complex float v2; make_cf(&v2, 793); struct Sffff r = a_10(v0, v1, v2); show_Sffff(&r); }
union Ud c_11(double p0, double p1, double p2, struct Sfi p3, struct Sdl p4, double p5, unsigned long p6, double p7, unsigned p8, struct Sld p9, struct Sx p10, long double p11) { show_db(&p0); show_db(&p1); show_db(&p2); show_Sfi(&p3); show_Sdl(&p4); show_db(&p5); show_ul(&p6); show_db(&p7); show_ui(&p8); show_Sld(&p9); show_Sx(&p10); show_ld(&p11); union Ud r; make_Ud(&r, 580); return r; }
static void m_11(void) { double v0; make_db(&v0, 637); double v1; make_db(&v1, 907); double v2; make_db(&v2, 441); struct Sfi v3; make_Sfi(&v3, 54); struct Sdl v4; make_Sdl(&v4, 381); double v5; make_db(&v5, 642); unsigned long v6; make_ul(&v6, 508); double v7; make_db(&v7, 778); unsigned v8; make_ui(&v8, 719); struct Sld v9; make_Sld(&v9, 322); struct Sx v10; make_Sx(&v10, 430); long double v11; make_ld(&v11, 973); union Ud (*volatile f)(double, double, double, struct Sfi, struct Sdl, double, unsigned long, double, unsigned, struct Sld, struct Sx, long double) = a_11; union Ud r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_Ud(&r); }
char * c_12(_Complex float p0, struct Sfl p1, struct Sll p2) { show_cf(&p0); show_Sfl(&p1); show_Sll(&p2); char * r; make_pt(&r, 992); return r; }
static void m_12(void) { _Complex float v0; make_cf(&v0, 891); struct Sfl v1; make_Sfl(&v1, 268); struct Sll v2; make_Sll(&v2, 124); char * r = a_12(v0, v1, v2); show_pt(&r); }
struct Sfl c_13(struct Sccc p0) { show_Sccc(&p0); struct Sfl r; make_Sfl(&r, 544); return r; }
static void m_13(void) { struct Sccc v0; make_Sccc(&v0, 831); struct Sfl (*volatile f)(struct Sccc) = a_13; struct Sfl r = f(v0); show_Sfl(&r); }
void c_14(long p0, unsigned short p1, struct Sddd p2, unsigned p3, struct Sddd p4, struct Sifd p5, struct Sddd p6, struct Sffi p7, struct Sdl p8) { show_sl(&p0); show_us(&p1); show_Sddd(&p2); show_ui(&p3); show_Sddd(&p4); show_Sifd(&p5); show_Sddd(&p6); show_Sffi(&p7); show_Sdl(&p8); }
static void m_14(void) { long v0; make_sl(&v0, 109); unsigned short v1; make_us(&v1, 567); struct Sddd v2; make_Sddd(&v2, 766); unsigned v3; make_ui(&v3, 102); struct Sddd v4; make_Sddd(&v4, 956); struct Sifd v5; make_Sifd(&v5, 566); struct Sddd v6; make_Sddd(&v6, 62); struct Sffi v7; make_Sffi(&v7, 563); struct Sdl v8; make_Sdl(&v8, 332); a_14(v0, v1, v2, v3, v4, v5, v6, v7, v8); }
struct Sfi c_15(float p0, struct Sdl p1, struct Sffi p2, struct Sld p3, union Ud p4, long double p5, char * p6, struct Sll p7, struct Sddd p8) { show_fl(&p0); show_Sdl(&p1); show_Sffi(&p2); show_Sld(&p3); show_Ud(&p4); show_ld(&p5); show_pt(&p6); show_Sll(&p7); show_Sddd(&p8); struct Sfi r; make_Sfi(&r, 164); return r; }
static void m_15(void) { float v0; make_fl(&v0, 495); struct Sdl v1; make_Sdl(&v1, 159); struct Sffi v2; make_Sffi(&v2, 658); struct Sld v3; make_Sld(&v3, 410); union Ud v4; make_Ud(&v4, 918); long double v5; make_ld(&v5, 908); char * v6; make_pt(&v6, 152); struct Sll v7; make_Sll(&v7, 166); struct Sddd v8; make_Sddd(&v8, 98); struct Sfi (*volatile f)(float, struct Sdl, struct Sffi, struct Sld, union Ud, long double, char *, struct Sll, struct Sddd) = a_15; struct Sfi r = f(v0, v1, v2, v3, v4, v5, v6, v7, v8); show_Sfi(&r); }
int c_16(int n, struct Sccc p0, struct Sl p1, ...) { __builtin_va_list l, m; __builtin_va_start(l, p1); show_Sccc(&p0); show_Sl(&p1); { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Sfi x = __builtin_va_arg(l, struct Sfi); show_Sfi(&x); } __builtin_va_copy(m, l); { struct Sfl x = __builtin_va_arg(l, struct Sfl); show_Sfl(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sdl x = __builtin_va_arg(l, struct Sdl); show_Sdl(&x); } { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Siiff x = __builtin_va_arg(l, struct Siiff); show_Siiff(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } { struct Sfl x = __builtin_va_arg(m, struct Sfl); show_Sfl(&x); } __builtin_va_end(l); return n + 12; }
static void m_16(void) { struct Sccc v0; make_Sccc(&v0, 222); struct Sl v1; make_Sl(&v1, 314); struct Sffi v2; make_Sffi(&v2, 23); struct Sfi v3; make_Sfi(&v3, 274); struct Sfl v4; make_Sfl(&v4, 490); long v5; make_sl(&v5, 823); struct Sf v6; make_Sf(&v6, 391); long v7; make_sl(&v7, 205); struct Sdl v8; make_Sdl(&v8, 176); struct Sffi v9; make_Sffi(&v9, 583); struct Siiff v10; make_Siiff(&v10, 369); struct Sff v11; make_Sff(&v11, 244); int r = a_16(16, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11); show_si(&r); }
int c_17(int n, struct Sdd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sdd(&p0); { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Sccc x = __builtin_va_arg(l, struct Sccc); show_Sccc(&x); } __builtin_va_end(l); return n + 3; }
static void m_17(void) { struct Sdd v0; make_Sdd(&v0, 479); struct Sdd v1; make_Sdd(&v1, 594); struct Sccc v2; make_Sccc(&v2, 854); int (*volatile f)(int, struct Sdd, ...) = a_17; int r = f(17, v0, v1, v2); show_si(&r); }
int c_18(int n, unsigned short p0, union Uf p1, int p2, struct Sffi p3, struct Sf p4, ...) { __builtin_va_list l, m; __builtin_va_start(l, p4); show_us(&p0); show_Uf(&p1); show_si(&p2); show_Sffi(&p3); show_Sf(&p4); { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } __builtin_va_end(l); return n + 6; }
static void m_18(void) { unsigned short v0; make_us(&v0, 691); union Uf v1; make_Uf(&v1, 70); int v2; make_si(&v2, 981); struct Sffi v3; make_Sffi(&v3, 222); struct Sf v4; make_Sf(&v4, 874); struct Sld v5; make_Sld(&v5, 260); int r = a_18(18, v0, v1, v2, v3, v4, v5); show_si(&r); }
int c_19(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Scd x = __builtin_va_arg(l, struct Scd); show_Scd(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } __builtin_va_end(l); return n + 2; }
static void m_19(void) { struct Scd v0; make_Scd(&v0, 691); long v1; make_sl(&v1, 879); int (*volatile f)(int, ...) = a_19; int r = f(19, v0, v1); show_si(&r); }
int c_20(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { long x = __builtin_va_arg(l, long); show_sl(&x); } { int x = __builtin_va_arg(l, int); show_si(&x); } __builtin_va_copy(m, l); { unsigned long x = __builtin_va_arg(l, unsigned long); show_ul(&x); } { unsigned long x = __builtin_va_arg(m, unsigned long); show_ul(&x); } __builtin_va_end(l); return n + 3; }
static void m_20(void) { long v0; make_sl(&v0, 87); int v1; make_si(&v1, 120); unsigned long v2; make_ul(&v2, 94); int r = a_20(20, v0, v1, v2); show_si(&r); }
int c_21(int n, struct Sddd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sddd(&p0); { int x = __builtin_va_arg(l, int); show_si(&x); } { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } __builtin_va_copy(m, l); { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } { struct Sf x = __builtin_va_arg(m, struct Sf); show_Sf(&x); } __builtin_va_end(l); return n + 4; }
static void m_21(void) { struct Sddd v0; make_Sddd(&v0, 339); int v1; make_si(&v1, 446); struct Sld v2; make_Sld(&v2, 388); struct Sf v3; make_Sf(&v3, 497); int (*volatile f)(int, struct Sddd, ...) = a_21; int r = f(21, v0, v1, v2, v3); show_si(&r); }
int c_22(int n, ...) { __builtin_va_list l, m; __builtin_va_start(l, n); { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } __builtin_va_end(l); return n + 2; }
static void m_22(void) { struct Slll v0; make_Slll(&v0, 128); struct Sf v1; make_Sf(&v1, 557); int r = a_22(22, v0, v1); show_si(&r); }
int c_23(int n, unsigned p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_ui(&p0); { unsigned x = __builtin_va_arg(l, unsigned); show_ui(&x); } { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } __builtin_va_copy(m, l); { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Sdd x = __builtin_va_arg(m, struct Sdd); show_Sdd(&x); } __builtin_va_end(l); return n + 4; }
static void m_23(void) { unsigned v0; make_ui(&v0, 540); unsigned v1; make_ui(&v1, 963); struct Sdd v2; make_Sdd(&v2, 717); struct Sdd v3; make_Sdd(&v3, 383); int (*volatile f)(int, unsigned, ...) = a_23; int r = f(23, v0, v1, v2, v3); show_si(&r); }
int c_24(int n, struct Sd p0, ...) { __builtin_va_list l, m; __builtin_va_start(l, p0); show_Sd(&p0); { struct Sx x = __builtin_va_arg(l, struct Sx); show_Sx(&x); } { struct Sx x = __builtin_va_arg(l, struct Sx); show_Sx(&x); } __builtin_va_copy(m, l); { struct Sffi x = __builtin_va_arg(l, struct Sffi); show_Sffi(&x); } { struct Sffi x = __builtin_va_arg(m, struct Sffi); show_Sffi(&x); } __builtin_va_end(l); return n + 4; }
static void m_24(void) { struct Sd v0; make_Sd(&v0, 967); struct Sx v1; make_Sx(&v1, 984); struct Sx v2; make_Sx(&v2, 346); struct Sffi v3; make_Sffi(&v3, 688); int r = a_24(24, v0, v1, v2, v3); show_si(&r); }
int c_25(int n, struct Sld p0, unsigned p1, struct Sdd p2, double p3, struct Sx p4, ...) { __builtin_va_list l, m; __builtin_va_start(l, p4); show_Sld(&p0); show_ui(&p1); show_Sdd(&p2); show_db(&p3); show_Sx(&p4); { struct Sd x = __builtin_va_arg(l, struct Sd); show_Sd(&x); } { struct Sf x = __builtin_va_arg(l, struct Sf); show_Sf(&x); } __builtin_va_copy(m, l); { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sd x = __builtin_va_arg(l, struct Sd); show_Sd(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { __int128 x = __builtin_va_arg(l, __int128); show_ti(&x); } { struct Sll x = __builtin_va_arg(l, struct Sll); show_Sll(&x); } { struct Sld x = __builtin_va_arg(l, struct Sld); show_Sld(&x); } { long x = __builtin_va_arg(l, long); show_sl(&x); } { struct Sff x = __builtin_va_arg(l, struct Sff); show_Sff(&x); } { struct Sll x = __builtin_va_arg(l, struct Sll); show_Sll(&x); } { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Slll x = __builtin_va_arg(l, struct Slll); show_Slll(&x); } { struct Sdd x = __builtin_va_arg(l, struct Sdd); show_Sdd(&x); } { struct Slll x = __builtin_va_arg(m, struct Slll); show_Slll(&x); } __builtin_va_end(l); return n + 19; }
static void m_25(void) { struct Sld v0; make_Sld(&v0, 367); unsigned v1; make_ui(&v1, 102); struct Sdd v2; make_Sdd(&v2, 272); double v3; make_db(&v3, 277); struct Sx v4; make_Sx(&v4, 392); struct Sd v5; make_Sd(&v5, 54); struct Sf v6; make_Sf(&v6, 893); struct Slll v7; make_Slll(&v7, 139); struct Sd v8; make_Sd(&v8, 43); long v9; make_sl(&v9, 490); __int128 v10; make_ti(&v10, 516); struct Sll v11; make_Sll(&v11, 277); struct Sld v12; make_Sld(&v12, 253); long v13; make_sl(&v13, 712); struct Sff v14; make_Sff(&v14, 787); struct Sll v15; make_Sll(&v15, 527); struct Slll v16; make_Slll(&v16, 362); struct Slll v17; make_Slll(&v17, 896); struct Sdd v18; make_Sdd(&v18, 340); int (*volatile f)(int, struct Sld, unsigned, struct Sdd, double, struct Sx, ...) = a_25; int r = f(25, v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18); show_si(&r); }
int main(void) {
  printf("\n0a"); m_0(); printf("\n0b"); b_0();
  printf("\n1a"); m_1(); printf("\n1b"); b_1();
  printf("\n2a"); m_2(); printf("\n2b"); b_2();
  printf("\n3a"); m_3(); printf("\n3b"); b_3();
  printf("\n4a"); m_4(); printf("\n4b"); b_4();
  printf("\n5a"); m_5(); printf("\n5b"); b_5();
  printf("\n6a"); m_6(); printf("\n6b"); b_6();
  printf("\n7a"); m_7(); printf("\n7b"); b_7();
  printf("\n8a"); m_8(); printf("\n8b"); b_8();
  printf("\n9a"); m_9(); printf("\n9b"); b_9();
  printf("\n10a"); m_10(); printf("\n10b"); b_10();
  printf("\n11a"); m_11(); printf("\n11b"); b_11();
  printf("\n12a"); m_12(); printf("\n12b"); b_12();
  printf("\n13a"); m_13(); printf("\n13b"); b_13();
  printf("\n14a"); m_14(); printf("\n14b"); b_14();
  printf("\n15a"); m_15(); printf("\n15b"); b_15();
  printf("\n16a"); m_16(); printf("\n16b"); b_16();
  printf("\n17a"); m_17(); printf("\n17b"); b_17();
  printf("\n18a"); m_18(); printf("\n18b"); b_18();
  printf("\n19a"); m_19(); printf("\n19b"); b_19();
  printf("\n20a"); m_20(); printf("\n20b"); b_20();
  printf("\n21a"); m_21(); printf("\n21b"); b_21();
  printf("\n22a"); m_22(); printf("\n22b"); b_22();
  printf("\n23a"); m_23(); printf("\n23b"); b_23();
  printf("\n24a"); m_24(); printf("\n24b"); b_24();
  printf("\n25a"); m_25(); printf("\n25b"); b_25();
  puts(""); return 0;
}
