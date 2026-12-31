/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* Initializers of objects of static storage that are not constant (C23 6.7.11p5), at file scope and in a block, gcc 15.2's errors: ci ran
   each when the program is loaded, `static unsigned v = f (1);` without a word (c-silent-4-1223). Those gcc takes:
   test/c/run/static-init-const.c. Arbace's own, EPL-1.0. */
typedef __UINTPTR_TYPE__ up; typedef __SIZE_TYPE__ st; int f(int); static int sf(int x) { return x + 1; } extern int ei; int gi = 1; const int ci = 2; static const int sci = 3; const volatile int cvi = 4; constexpr int kx = 5; int ar[4]; const int car[3] = {1, 2, 3}; struct S { int a, b[3]; struct S *n; } gs; const struct S cs = {1, {2}, 0}; int *gp = &gi; int *const cp = &gi; extern struct S arr[]; const char str[] = "abc"; double gd = 1.5; const double cd = 2.5; enum E { E1 = 7 }; const float cf = 1.f; struct S sfn(void); static inline int inl(void) { return 3; } union U { int i; float f; }; extern int fd2(int) __attribute__((const)); _Complex double gz; char *const ccp = "xyz"; const int *cip = car; const int cn = 3; _Thread_local int tl; int fv(int, ...);
extern const int eci; const int tci; const int *const cpi = &ci; extern int wk(void) __attribute__((weak)); extern int wo __attribute__((weak)); const struct S *const csp = &cs; typedef int v4 __attribute__((vector_size(16))); const v4 cv4 = {1,2,3,4}; const _Complex double ccd = 1.0 + 2.0i; const double cda[2] = {1.5}; const union U cu = {3}; const long cl = (long)&gi; const _Bool cb = 1; int ga2[3][4]; int *pa[3]; const struct S csa[2] = {{1}}; struct B { unsigned b : 3; } ; const struct B cbf = {5}; void vf(void); typedef int FT(int); const unsigned char uc = 200; double sqrt(double); st strlen(const char *); int abs(int); double sin(double); int memcmp(const void *, const void *, st); char *strchr(const char *, int); int isdigit(int); int toupper(int); int printf(const char *, ...); void *malloc(st);
static int r0 = f(1); /* { dg-error "constant" } */
void b1 (void) { static int r1 = sf(1); } /* { dg-error "constant" } */
static unsigned r2 = f(1); /* { dg-error "constant" } */
void b3 (void) { static int r3 = gi; } /* { dg-error "constant" } */
static int r4 = ei; /* { dg-error "constant" } */
void b5 (void) { static int r5 = cvi; } /* { dg-error "constant" } */
static int r6 = ar[0]; /* { dg-error "constant" } */
void b7 (void) { static int r7 = gs.a; } /* { dg-error "constant" } */
static int r8 = *car; /* { dg-error "constant" } */
void b9 (void) { static int* r9 = &ar[gi]; } /* { dg-error "constant" } */
static int* r10 = gp; /* { dg-error "constant" } */
void b11 (void) { static int* r11 = &*gp; } /* { dg-error "constant" } */
static int* r12 = gs.n->b; /* { dg-error "constant" } */
void b13 (void) { static int* r13 = &gs.n->a; } /* { dg-error "constant" } */
static up r14 = (up)&gi * 2; /* { dg-error "constant" } */
void b15 (void) { static up r15 = (up)&gi | 1; } /* { dg-error "constant" } */
static int r16 = (int)(long)&gi; /* { dg-error "constant" } */
void b17 (void) { static unsigned r17 = (up)&gi; } /* { dg-error "computable at load time" } */
static short r18 = (long)&gi; /* { dg-error "computable at load time" } */
void b19 (void) { static long r19 = &ar[1] - &gi; } /* { dg-error "constant" } */
static int r20 = gp == 0; /* { dg-error "constant" } */
void b21 (void) { static _Bool r21 = gp; } /* { dg-error "constant" } */
static int r22 = 1 && f(1); /* { dg-error "constant" } */
void b23 (void) { static int r23 = 1 ? f(1) : 3; } /* { dg-error "constant" } */
static int r24 = (f(1), 2); /* { dg-error "constant" } */
void b25 (void) { static int r25 = (1, 2); } /* { dg-error "constant" } */
static int r26 = (gi, 2); /* { dg-error "constant" } */
void b27 (void) { static int r27 = f(1) * 0; } /* { dg-error "constant" } */
static int r28 = sizeof(int[gi]); /* { dg-error "constant" } */
void b29 (void) { static int r29 = _Generic(gi, int: gi); } /* { dg-error "constant" } */
static int r30 = _Generic(1, int: f(1)); /* { dg-error "constant" } */
void b31 (void) { static double r31 = gd; } /* { dg-error "constant" } */
static double r32 = (double)gi; /* { dg-error "constant" } */
void b33 (void) { static int r33 = (int)gd; } /* { dg-error "constant" } */
static int r34 = 1 / 0; /* { dg-error "constant" } */
void b35 (void) { static int r35 = 1 % 0; } /* { dg-error "constant" } */
static double r36 = __builtin_fabs(gd); /* { dg-error "constant" } */
void b37 (void) { static int r37 = __builtin_popcount(gi); } /* { dg-error "constant" } */
static int r38 = __builtin_choose_expr(0, 2, gi); /* { dg-error "constant" } */
void b39 (void) { static int r39 = __builtin_expect(gi, 1); } /* { dg-error "constant" } */
static int r40 = __builtin_offsetof(struct S, b[gi]); /* { dg-error "constant" } */
void b41 (void) { static int r41 = __builtin_object_size(ar, 0); } /* { dg-error "constant" } */
static void* r42 = __builtin_return_address(0); /* { dg-error "constant" } */
static int r43 = fd2(1); /* { dg-error "constant" } */
void b44 (void) { static int r44 = inl(); } /* { dg-error "constant" } */
static struct S r45 = {f(1)}; /* { dg-error "constant" } */
void b46 (void) { static struct S r46 = {gi}; } /* { dg-error "constant" } */
static struct S r47 = {1, {gi}}; /* { dg-error "constant" } */
void b48 (void) { static struct S r48 = {.n = gs.n}; } /* { dg-error "constant" } */
static struct S r49 = gs; /* { dg-error "constant" } */
void b50 (void) { static struct S r50 = (struct S){gi, {2}, 0}; } /* { dg-error "constant" } */
static struct S r51 = (struct S){f(1)}; /* { dg-error "constant" } */
void b52 (void) { static struct S r52 = sfn(); } /* { dg-error "constant" } */
static int r53 = (int){gi}; /* { dg-error "constant" } */
void b54 (void) { static int r54 = (int){3} + 1; } /* { dg-error "constant" } */
void b55 (void) { static int* r55 = &(int){3}; } /* { dg-error "constant" } */
void b56 (void) { static int* r56 = (int[]){1, 2, 3}; } /* { dg-error "constant" } */
static int* r57 = (int[]){1, gi, 3}; /* { dg-error "constant" } */
void b58 (void) { static int* r58 = (int[3]){1, 2} + 1; } /* { dg-error "constant" } */
void b59 (void) { static int* r59 = &(int[]){1, 2, 3}[1]; } /* { dg-error "constant" } */
void b60 (void) { static struct S* r60 = &(struct S){1}; } /* { dg-error "constant" } */
static struct S* r61 = &(struct S){gi}; /* { dg-error "constant" } */
void b62 (void) { static int r62 = ((struct S){1, {2}, 0}).a; } /* { dg-error "constant" } */
static int r63[] = {1, 2, gi}; /* { dg-error "constant" } */
void b64 (void) { static char r64[] = {'a', gi}; } /* { dg-error "constant" } */
void b65 (void) { static union U r65 = {gi}; } /* { dg-error "constant" } */
static union U r66 = {.f = gd}; /* { dg-error "constant" } */
void b67 (void) { static int(* r67)(int) = gi ? f : sf; } /* { dg-error "constant" } */
static void* r68 = *&gp; /* { dg-error "constant" } */
void b69 (void) { static void* r69 = &tl; } /* { dg-error "constant" } */
static void* r70 = (void *)(long)(int)(long)&gi; /* { dg-error "constant" } */
void b71 (void) { static _Complex double r71 = gz; } /* { dg-error "constant" } */
static _Complex double r72 = gd; /* { dg-error "constant" } */
void b73 (void) { static double r73 = __real__ gz; } /* { dg-error "constant" } */
static int r74 = ({ 3; }); /* { dg-error "allowed only inside a function" } */
void b75 (void) { static int r75 = ({ gi; }); } /* { dg-error "constant" } */
static int r76 = gi = 3; /* { dg-error "constant" } */
void b77 (void) { static int r77 = gi++; } /* { dg-error "constant" } */
static int r78 = -gi; /* { dg-error "constant" } */
void b79 (void) { static int r79 = !gi; } /* { dg-error "constant" } */
static int r80 = (enum E)gi; /* { dg-error "constant" } */
void b81 (void) { static __int128 r81 = (__int128)&gi; } /* { dg-error "constant" } */
static double r82 = (double)(long)&gi; /* { dg-error "constant" } */
void b83 (void) { static _Bool r83 = gd; } /* { dg-error "constant" } */
static long r84 = (long)&ar[1] - (long)&gi; /* { dg-error "constant" } */
void b85 (void) { static up r85 = (up)ar + (up)ar; } /* { dg-error "constant" } */
static up r86 = -(up)ar; /* { dg-error "constant" } */
void b87 (void) { static int* r87 = gi + ar; } /* { dg-error "constant" } */
static int r88 = ((const int[]){1, 2})[1]; /* { dg-error "constant" } */
void b89 (void) { static int r89 = *"abc"; } /* { dg-error "constant" } */
static long double r90 = gd; /* { dg-error "constant" } */
void b91 (void) { static int r91 = gd > 1; } /* { dg-error "constant" } */
void b92 (void) { static int* r92 = 0 ? &gi : gp; } /* { dg-error "constant" } */
static int r93 = fv(1); /* { dg-error "constant" } */
void b94 (void) { static _BitInt(40) r94 = gi; } /* { dg-error "constant" } */
static int r95 = gi | 0; /* { dg-error "constant" } */
void b96 (void) { static int r96 = gi << 0; } /* { dg-error "constant" } */
static int r97 = gi * 1; /* { dg-error "constant" } */
void b98 (void) { static int r98 = 0 * f(1); } /* { dg-error "constant" } */
static int r99 = gd * 0; /* { dg-error "constant" } */
void b100 (void) { static int r100 = gd - gd; } /* { dg-error "constant" } */
static int r101 = gd == gd; /* { dg-error "constant" } */
void b102 (void) { static int r102 = gi ? gi : gi; } /* { dg-error "constant" } */
static int r103 = cvi * 0; /* { dg-error "constant" } */
void b104 (void) { static int r104 = cvi - cvi; } /* { dg-error "constant" } */
static int r105 = &gi == gp; /* { dg-error "constant" } */
void b106 (void) { static int r106 = &ar[gi] == ar; } /* { dg-error "constant" } */
static int r107 = &ar[1] < &gi; /* { dg-error "constant" } */
void b108 (void) { static int r108 = &gi && gi; } /* { dg-error "constant" } */
static int r109 = &gi ? gi : 2; /* { dg-error "constant" } */
void b110 (void) { static int r110 = wk == 0; } /* { dg-error "constant" } */
static int r111 = &wo == 0; /* { dg-error "constant" } */
void b112 (void) { static int r112 = !wk; } /* { dg-error "constant" } */
static int r113 = !&wo; /* { dg-error "constant" } */
void b114 (void) { static _Bool r114 = wk; } /* { dg-error "computable at load time" } */
static int r115 = wk ? 1 : 2; /* { dg-error "constant" } */
void b116 (void) { static up r116 = (up)&gi & ~7ul; } /* { dg-error "constant" } */
static up r117 = (up)&gi & 255; /* { dg-error "constant" } */
void b118 (void) { static up r118 = (up)&gi & 4; } /* { dg-error "constant" } */
static up r119 = (up)&gi >> 1; /* { dg-error "constant" } */
void b120 (void) { static up r120 = (up)&gi << 1; } /* { dg-error "constant" } */
static up r121 = (up)&gi ^ 1; /* { dg-error "constant" } */
void b122 (void) { static up r122 = ~(up)&gi; } /* { dg-error "constant" } */
static up r123 = 4 - (up)&gi; /* { dg-error "constant" } */
void b124 (void) { static up r124 = (up)&gi + gi; } /* { dg-error "constant" } */
static up r125 = (up)&gi > 5; /* { dg-error "constant|computable at load time" } */
void b126 (void) { static long r126 = &ar[3] - &gs.a; } /* { dg-error "constant" } */
static int r127 = (char)(up)&gi; /* { dg-error "constant|computable at load time" } */
void b128 (void) { static _Bool r128 = (up)&gi; } /* { dg-error "computable at load time" } */
static _Bool r129 = (up)&gi + 4; /* { dg-error "computable at load time" } */
void b130 (void) { static _Bool r130 = "a"; } /* { dg-error "computable at load time" } */
static st r131 = (st)&((struct S *)0)->b[gi]; /* { dg-error "constant" } */
void b132 (void) { static int r132 = *cpi; } /* { dg-error "constant" } */
static int r133 = cpi[0]; /* { dg-error "constant" } */
void b134 (void) { static int r134 = csp->a; } /* { dg-error "constant" } */
static int* r135 = &gs.n[0].a; /* { dg-error "constant" } */
void b136 (void) { static int* r136 = ga2[gi]; } /* { dg-error "constant" } */
static int* r137 = pa[0]; /* { dg-error "constant" } */
void b138 (void) { static const char* r138 = "abc" + gi; } /* { dg-error "constant" } */
static const char* r139 = gi ? "a" : "b"; /* { dg-error "constant" } */
void b140 (void) { static const char* r140 = (char[]){"abc"}; } /* { dg-error "constant" } */
static int r141 = eci; /* { dg-error "constant" } */
void b142 (void) { static int r142 = tci; } /* { dg-error "constant" } */
static int r143 = cl; /* { dg-error "computable at load time" } */
void b144 (void) { static float r144 = cu.f; } /* { dg-error "constant" } */
static int r145 = csa[1].a; /* { dg-error "constant" } */
void b146 (void) { static int r146 = csa[ci - 1].b[0]; } /* { dg-error "constant" } */
static int r147 = (csa + 1)->a; /* { dg-error "constant" } */
void b148 (void) { static int r148 = csa->a; } /* { dg-error "constant" } */
static double r149 = cda[1]; /* { dg-error "constant" } */
void b150 (void) { static v4 r150 = {1, gi}; } /* { dg-error "constant" } */
static v4 r151 = (v4){1} + (v4){2}; /* { dg-error "constant" } */
void b152 (void) { static int r152 = cv4[1]; } /* { dg-error "constant" } */
static int r153 = !gp; /* { dg-error "constant" } */
void b154 (void) { static void* r154 = (void *)gi; } /* { dg-error "constant" } */
void b155 (void) { static void* r155 = &(int){1}; } /* { dg-error "constant" } */
void b156 (void) { static void* r156 = gs.n; } /* { dg-error "constant" } */
static void* r157 = __builtin_frame_address(0); /* { dg-error "constant" } */
void b158 (void) { static void* r158 = __builtin_alloca(4); } /* { dg-error "constant" } */
static void* r159 = malloc(4); /* { dg-error "constant" } */
static double r160 = sqrt(gd); /* { dg-error "constant" } */
void b161 (void) { static double r161 = sqrt(cd); } /* { dg-error "constant" } */
void b162 (void) { static int r162 = abs(gi); } /* { dg-error "constant" } */
static int r163 = toupper('a'); /* { dg-error "constant" } */
void b164 (void) { static int r164 = printf("a"); } /* { dg-error "constant" } */
static int r165 = __builtin_printf("a"); /* { dg-error "constant" } */
void b166 (void) { static int r166 = __builtin_toupper('a'); } /* { dg-error "constant" } */
static int r167 = __builtin_isfinite(cd); /* { dg-error "constant" } */
void b168 (void) { static int r168 = __builtin_isnan(gd); } /* { dg-error "constant" } */
void b169 (void) { static int r169 = __builtin_mul_overflow_p(gi, 2, 0); } /* { dg-error "constant" } */
static int r170 = __builtin_add_overflow(1, 2, (int *)0); /* { dg-error "constant" } */
void b171 (void) { static void* r171 = __builtin_assume_aligned(&ar, 4); } /* { dg-error "constant" } */
static int r172 = __builtin_object_size("abc", 0); /* { dg-error "constant" } */
void b173 (void) { static int r173 = __builtin_dynamic_object_size("abc", 0); } /* { dg-error "constant" } */
void b174 (void) { static _Complex double r174 = __builtin_complex(1.0, gd); } /* { dg-error "constant" } */
static long r175 = __builtin_lrint(2.5); /* { dg-error "constant" } */
void b176 (void) { static int r176 = __builtin_signbit(gd); } /* { dg-error "constant" } */
static int r177 = __atomic_load_n(&gi, 0); /* { dg-error "constant" } */
void b178 (void) { static int r178 = __sync_fetch_and_add(&gi, 1); } /* { dg-error "constant" } */
static int r179 = ({ int a = 3; a; }); /* { dg-error "allowed only inside a function" } */
void b180 (void) { static int r180 = ({ 1; 2; }); } /* { dg-error "constant" } */
static int r181 = ({ int a = 3; 4; }); /* { dg-error "allowed only inside a function" } */
void b182 (void) { static int r182 = ({ (void)0; 4; }); } /* { dg-error "constant" } */
static int r183 = {gi}; /* { dg-error "constant" } */
void b184 (void) { static struct S r184 = {1, 2, 3, 4, (void *)gi}; } /* { dg-error "constant" } */
void b185 (void) { static struct S r185 = {.b = {[ci] = 1}}; } /* { dg-error "nonconstant array index" } */
static struct S r186 = {.b = {[1] = f(1)}}; /* { dg-error "constant" } */
void b187 (void) { static struct S r187 = {(up)&gi}; } /* { dg-error "computable at load time" } */
static struct S r188 = {(int)(up)&gi}; /* { dg-error "constant" } */
void b189 (void) { static struct S r189 = *csp; } /* { dg-error "constant" } */
static struct S r190 = (gi, cs); /* { dg-error "constant" } */
void b191 (void) { static struct S r191 = (struct S){.a = ci}; } /* { dg-error "constant" } */
static struct B r192 = {gi}; /* { dg-error "constant" } */
void b193 (void) { static struct S r193[] = {{1}, gs}; } /* { dg-error "constant" } */
static struct S r194[] = {[1].a = gi}; /* { dg-error "constant" } */
void b195 (void) { static struct S r195[] = {(struct S){gi}, {2}}; } /* { dg-error "constant" } */
static int* r196[] = {&gi, gp}; /* { dg-error "constant" } */
void b197 (void) { static int* r197[] = {(int[]){1, 2}, &gi}; } /* { dg-error "constant" } */
static int r198[] = {(long)&gi}; /* { dg-error "computable at load time" } */
static int r199 = "ab" - "cd"; /* { dg-error "constant|computable at load time" } */
void b200 (void) { static int r200 = "bcd" - &"abcd"[1]; } /* { dg-error "constant|computable at load time" } */
static int r201 = "ab" - "ab\0"; /* { dg-error "constant|computable at load time" } */
void b202 (void) { static int r202 = "ab" < "cd"; } /* { dg-error "constant|computable at load time" } */
static auto r203 = f(1); /* { dg-error "constant" } */
static __auto_type r204 = gi; /* { dg-error "constant" } */
void b205 (void) { static auto r205 = f(2); } /* { dg-error "constant" } */
void b206 (void) { static const auto r206 = gi + 1; } /* { dg-error "constant" } */
void b207 (void) { const auto x = gi; static int r207 = x; } /* { dg-error "constant" } */
void b208 (void) { auto x = 3; static int r208 = x; } /* { dg-error "constant" } */
static const auto ck = 5; static int cz = ck; void bk (void) { const auto x = 3; static int z = x + 100 / ck; }
static _Bool r209 = ar + 1; /* { dg-error "computable at load time" } */
void b210 (void) { static struct { int k; _Bool b; } r210 = {1, &ar[0]}; } /* { dg-error "computable at load time" } */
static _Bool r211 = &gs.a; /* { dg-error "computable at load time" } */
void b212 (void) { static struct { int k; _Bool b; } r212 = {1, "a"}; } /* { dg-error "computable at load time" } */
static _Bool r213 = (char *)&gi + 1; /* { dg-error "computable at load time" } */
/* one number, or one half of the numbers, makes the other answer */
static int r214 = gi == 5; /* { dg-error "constant" } */
void b215 (void) { static int r215 = gi % 1000 == 77; } /* { dg-error "constant" } */
static int r216 = gi * 3 == 15; /* { dg-error "constant" } */
void b217 (void) { static int r217 = (gi ^ 9) == 0; } /* { dg-error "constant" } */
static int r218 = (gi << 2) == 20; /* { dg-error "constant" } */
void b219 (void) { static int r219 = gi == 300 || gi == 301; } /* { dg-error "constant" } */
static _Bool gb0, gb1, gb2, gb3, gb4, gb5, gb6, gb7, gb8, gb9;
static int r220 = gb0 + 1; /* { dg-error "constant" } */
static int r221 = gb1 + 1; /* { dg-error "constant" } */
static int r222 = gb2 + 1; /* { dg-error "constant" } */
static int r223 = gb3 + 1; /* { dg-error "constant" } */
static int r224 = gb4 + 1; /* { dg-error "constant" } */
static int r225 = gb5 + 1; /* { dg-error "constant" } */
static int r226 = gb6 + 1; /* { dg-error "constant" } */
static int r227 = gb7 + 1; /* { dg-error "constant" } */
static int r228 = gb8 + 1; /* { dg-error "constant" } */
static int r229 = gb9 + 1; /* { dg-error "constant" } */
extern const int due; const int late = -3; const volatile int wait = 1; int *const shelf = &gi; struct fee { int days; long sum; };
static int r230 = __builtin_abs(late); /* { dg-error "constant" } */
void b231 (void) { static int r231 = __builtin_abs(late + 1); } /* { dg-error "constant" } */
static int r232 = __builtin_abs(late > 0 ? 1 : late); /* { dg-error "constant" } */
void b233 (void) { static int r233 = __builtin_popcount(late ? late : 2); } /* { dg-error "constant" } */
static int r234 = __builtin_popcount(shelf == 0); /* { dg-error "constant" } */
void b235 (void) { static int r235 = __builtin_popcount(!shelf); } /* { dg-error "constant" } */
static int r236 = __builtin_abs(due == 0); /* { dg-error "constant" } */
void b237 (void) { static int r237 = __builtin_abs(!wait); } /* { dg-error "constant" } */
static int r238 = __builtin_abs(gi < 3); /* { dg-error "constant" } */
void b239 (void) { static int r239 = __builtin_expect(late, 1); } /* { dg-error "constant" } */
static int r240 = __builtin_expect(late, 1) < 2; /* { dg-error "constant" } */
void b241 (void) { static int r241 = __builtin_abs(__builtin_expect(late, 1) < 2); } /* { dg-error "constant" } */
void b242 (void) { static struct fee r242 = (struct fee){1, late < 0}; } /* { dg-error "constant" } */
void b243 (void) { static struct fee r243 = (struct fee){1, !late}; } /* { dg-error "constant" } */
void b244 (void) { static struct fee r244 = (struct fee){1, __builtin_expect(late < 0, 1)}; } /* { dg-error "constant" } */
