/* A thread's memory in a static executable (doc/core/BACKEND-PILOT.md §31.4), a line a part, stacks.out gcc 15.2.0's output:
   thread-locals aligned past a cache line, the stack size a program asks for, a stack that runs out (alone, and recovered from on
   another stack; by a function of so many locals that the arena ends before the stack), and what ended threads and children leave
   mapped. After the review of cr12-exe2-1222 (F2 to F6). An argument selects parts by letter. */
#define _GNU_SOURCE
#include <pthread.h>
#include <sched.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static _Thread_local char pad = 1;
static _Thread_local _Alignas(256) int x = 5;
static _Thread_local _Alignas(4096) char y[70];
static void *aligned(void *p) {
  pad++; x++; y[69]++;
  printf(" %d %d %d %d %d", (int) ((uintptr_t) &x % 256), (int) ((uintptr_t) y % 4096), pad, x, y[69]);
  return 0;
}

static long n;
__attribute__((noinline)) static long rec(long k) { if (k == 0) return 0; volatile long v = k; return rec(k - 1) + v; }
static void *deep(void *p) { return (void *) rec(n); }

static __thread sigjmp_buf env;
static __thread volatile int got;
static void handler(int s) { got = s + (int) rec(1000) - 500500; siglongjmp(env, 1); }
__attribute__((noinline)) static long inf(long k) { volatile long v = k; return inf(k + 1) + v; }
__attribute__((noinline)) static long wide(long k) {
  long a0 = k + 0, a1 = k + 1, a2 = k + 2, a3 = k + 3, a4 = k + 4, a5 = k + 5, a6 = k + 6, a7 = k + 7, a8 = k + 8, a9 = k + 9,
    a10 = k + 10, a11 = k + 11, a12 = k + 12, a13 = k + 13, a14 = k + 14, a15 = k + 15, a16 = k + 16, a17 = k + 17, a18 = k
    + 18, a19 = k + 19, a20 = k + 20, a21 = k + 21, a22 = k + 22, a23 = k + 23, a24 = k + 24, a25 = k + 25, a26 = k + 26,
    a27 = k + 27, a28 = k + 28, a29 = k + 29, a30 = k + 30, a31 = k + 31, a32 = k + 32, a33 = k + 33, a34 = k + 34, a35 = k
    + 35, a36 = k + 36, a37 = k + 37, a38 = k + 38, a39 = k + 39, a40 = k + 40, a41 = k + 41, a42 = k + 42, a43 = k + 43,
    a44 = k + 44, a45 = k + 45, a46 = k + 46, a47 = k + 47, a48 = k + 48, a49 = k + 49, a50 = k + 50, a51 = k + 51, a52 = k
    + 52, a53 = k + 53, a54 = k + 54, a55 = k + 55, a56 = k + 56, a57 = k + 57, a58 = k + 58, a59 = k + 59, a60 = k + 60,
    a61 = k + 61, a62 = k + 62, a63 = k + 63, a64 = k + 64, a65 = k + 65, a66 = k + 66, a67 = k + 67, a68 = k + 68, a69 = k
    + 69, a70 = k + 70, a71 = k + 71, a72 = k + 72, a73 = k + 73, a74 = k + 74, a75 = k + 75, a76 = k + 76, a77 = k + 77,
    a78 = k + 78, a79 = k + 79, a80 = k + 80, a81 = k + 81, a82 = k + 82, a83 = k + 83, a84 = k + 84, a85 = k + 85, a86 = k
    + 86, a87 = k + 87, a88 = k + 88, a89 = k + 89, a90 = k + 90, a91 = k + 91, a92 = k + 92, a93 = k + 93, a94 = k + 94,
    a95 = k + 95, a96 = k + 96, a97 = k + 97, a98 = k + 98, a99 = k + 99, a100 = k + 100, a101 = k + 101, a102 = k + 102,
    a103 = k + 103, a104 = k + 104, a105 = k + 105, a106 = k + 106, a107 = k + 107, a108 = k + 108, a109 = k + 109, a110 = k
    + 110, a111 = k + 111, a112 = k + 112, a113 = k + 113, a114 = k + 114, a115 = k + 115, a116 = k + 116, a117 = k + 117,
    a118 = k + 118, a119 = k + 119, a120 = k + 120, a121 = k + 121, a122 = k + 122, a123 = k + 123, a124 = k + 124, a125 = k
    + 125, a126 = k + 126, a127 = k + 127, a128 = k + 128, a129 = k + 129, a130 = k + 130, a131 = k + 131, a132 = k + 132,
    a133 = k + 133, a134 = k + 134, a135 = k + 135, a136 = k + 136, a137 = k + 137, a138 = k + 138, a139 = k + 139, a140 = k
    + 140, a141 = k + 141, a142 = k + 142, a143 = k + 143, a144 = k + 144, a145 = k + 145, a146 = k + 146, a147 = k + 147,
    a148 = k + 148, a149 = k + 149, a150 = k + 150, a151 = k + 151, a152 = k + 152, a153 = k + 153, a154 = k + 154, a155 = k
    + 155, a156 = k + 156, a157 = k + 157, a158 = k + 158, a159 = k + 159, a160 = k + 160, a161 = k + 161, a162 = k + 162,
    a163 = k + 163, a164 = k + 164, a165 = k + 165, a166 = k + 166, a167 = k + 167, a168 = k + 168, a169 = k + 169, a170 = k
    + 170, a171 = k + 171, a172 = k + 172, a173 = k + 173, a174 = k + 174, a175 = k + 175, a176 = k + 176, a177 = k + 177,
    a178 = k + 178, a179 = k + 179, a180 = k + 180, a181 = k + 181, a182 = k + 182, a183 = k + 183, a184 = k + 184, a185 = k
    + 185, a186 = k + 186, a187 = k + 187, a188 = k + 188, a189 = k + 189, a190 = k + 190, a191 = k + 191, a192 = k + 192,
    a193 = k + 193, a194 = k + 194, a195 = k + 195, a196 = k + 196, a197 = k + 197, a198 = k + 198, a199 = k + 199, a200 = k
    + 200, a201 = k + 201, a202 = k + 202, a203 = k + 203, a204 = k + 204, a205 = k + 205, a206 = k + 206, a207 = k + 207,
    a208 = k + 208, a209 = k + 209, a210 = k + 210, a211 = k + 211, a212 = k + 212, a213 = k + 213, a214 = k + 214, a215 = k
    + 215, a216 = k + 216, a217 = k + 217, a218 = k + 218, a219 = k + 219, a220 = k + 220, a221 = k + 221, a222 = k + 222,
    a223 = k + 223, a224 = k + 224, a225 = k + 225, a226 = k + 226, a227 = k + 227, a228 = k + 228, a229 = k + 229, a230 = k
    + 230, a231 = k + 231, a232 = k + 232, a233 = k + 233, a234 = k + 234, a235 = k + 235, a236 = k + 236, a237 = k + 237,
    a238 = k + 238, a239 = k + 239, a240 = k + 240, a241 = k + 241, a242 = k + 242, a243 = k + 243, a244 = k + 244, a245 = k
    + 245, a246 = k + 246, a247 = k + 247, a248 = k + 248, a249 = k + 249, a250 = k + 250, a251 = k + 251, a252 = k + 252,
    a253 = k + 253, a254 = k + 254, a255 = k + 255, a256 = k + 256, a257 = k + 257, a258 = k + 258, a259 = k + 259, a260 = k
    + 260, a261 = k + 261, a262 = k + 262, a263 = k + 263, a264 = k + 264, a265 = k + 265, a266 = k + 266, a267 = k + 267,
    a268 = k + 268, a269 = k + 269, a270 = k + 270, a271 = k + 271, a272 = k + 272, a273 = k + 273, a274 = k + 274, a275 = k
    + 275, a276 = k + 276, a277 = k + 277, a278 = k + 278, a279 = k + 279, a280 = k + 280, a281 = k + 281, a282 = k + 282,
    a283 = k + 283, a284 = k + 284, a285 = k + 285, a286 = k + 286, a287 = k + 287, a288 = k + 288, a289 = k + 289, a290 = k
    + 290, a291 = k + 291, a292 = k + 292, a293 = k + 293, a294 = k + 294, a295 = k + 295, a296 = k + 296, a297 = k + 297,
    a298 = k + 298, a299 = k + 299;
  k = wide(k + 1);
  return a0 + a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12 + a13 + a14 + a15 + a16 + a17 + a18 + a19 + a20 + a21
    + a22 + a23 + a24 + a25 + a26 + a27 + a28 + a29 + a30 + a31 + a32 + a33 + a34 + a35 + a36 + a37 + a38 + a39 + a40 + a41
    + a42 + a43 + a44 + a45 + a46 + a47 + a48 + a49 + a50 + a51 + a52 + a53 + a54 + a55 + a56 + a57 + a58 + a59 + a60 + a61
    + a62 + a63 + a64 + a65 + a66 + a67 + a68 + a69 + a70 + a71 + a72 + a73 + a74 + a75 + a76 + a77 + a78 + a79 + a80 + a81
    + a82 + a83 + a84 + a85 + a86 + a87 + a88 + a89 + a90 + a91 + a92 + a93 + a94 + a95 + a96 + a97 + a98 + a99 + a100 +
    a101 + a102 + a103 + a104 + a105 + a106 + a107 + a108 + a109 + a110 + a111 + a112 + a113 + a114 + a115 + a116 + a117 +
    a118 + a119 + a120 + a121 + a122 + a123 + a124 + a125 + a126 + a127 + a128 + a129 + a130 + a131 + a132 + a133 + a134 +
    a135 + a136 + a137 + a138 + a139 + a140 + a141 + a142 + a143 + a144 + a145 + a146 + a147 + a148 + a149 + a150 + a151 +
    a152 + a153 + a154 + a155 + a156 + a157 + a158 + a159 + a160 + a161 + a162 + a163 + a164 + a165 + a166 + a167 + a168 +
    a169 + a170 + a171 + a172 + a173 + a174 + a175 + a176 + a177 + a178 + a179 + a180 + a181 + a182 + a183 + a184 + a185 +
    a186 + a187 + a188 + a189 + a190 + a191 + a192 + a193 + a194 + a195 + a196 + a197 + a198 + a199 + a200 + a201 + a202 +
    a203 + a204 + a205 + a206 + a207 + a208 + a209 + a210 + a211 + a212 + a213 + a214 + a215 + a216 + a217 + a218 + a219 +
    a220 + a221 + a222 + a223 + a224 + a225 + a226 + a227 + a228 + a229 + a230 + a231 + a232 + a233 + a234 + a235 + a236 +
    a237 + a238 + a239 + a240 + a241 + a242 + a243 + a244 + a245 + a246 + a247 + a248 + a249 + a250 + a251 + a252 + a253 +
    a254 + a255 + a256 + a257 + a258 + a259 + a260 + a261 + a262 + a263 + a264 + a265 + a266 + a267 + a268 + a269 + a270 +
    a271 + a272 + a273 + a274 + a275 + a276 + a277 + a278 + a279 + a280 + a281 + a282 + a283 + a284 + a285 + a286 + a287 +
    a288 + a289 + a290 + a291 + a292 + a293 + a294 + a295 + a296 + a297 + a298 + a299;
}
static void *over(void *f) {
  stack_t st = { 0 };
  st.ss_sp = malloc(65536); st.ss_size = 65536;
  sigaltstack(&st, 0);
  if (sigsetjmp(env, 1) == 0) return (void *) ((long (*)(long)) f)(0);
  /* and once more: the bounds are the thread's again */
  if (got == SIGSEGV && sigsetjmp(env, 1) == 0) { got = 0; return (void *) ((long (*)(long)) f)(0); }
  return (void *) (long) got;
}

static long thread(void *(*f)(void *), void *arg, long bytes) {
  pthread_t t; pthread_attr_t a; void *r;
  pthread_attr_init(&a);
  if (bytes && pthread_attr_setstacksize(&a, bytes)) return -1;
  if (pthread_create(&t, &a, f, arg)) return -2;
  pthread_join(t, &r);
  return (long) r;
}

static void *nothing(void *p) { return p; }
static int child(void *p) { return 7; }
static long mapped(void) {
  FILE *q = fopen("/proc/self/statm", "r"); long v = -1;
  if (q) { if (fscanf(q, "%ld", &v) != 1) v = -1; fclose(q); }
  return v * 4 / 1024;
}

int main(int argc, char **argv) {
  const char *p = argc > 1 ? argv[1] : "adsowm";
  setvbuf(stdout, 0, _IOLBF, 0);
  if (strchr(p, 'a')) { printf("aligned:"); aligned(0); thread(aligned, 0, 0); thread(aligned, 0, 0); puts(""); }
  if (strchr(p, 'd')) { n = 1000000; printf("deep: %ld\n", thread(deep, 0, 256L << 20)); }
  if (strchr(p, 's')) {
    int st; fflush(stdout);
    pid_t c = fork();
    if (c == 0) { n = 200000; thread(deep, 0, 1L << 20); _exit(0); }
    waitpid(c, &st, 0);
    printf("small: %d\n", WIFSIGNALED(st) ? WTERMSIG(st) : -1);
  }
  struct sigaction a = { 0 };
  a.sa_handler = handler; a.sa_flags = SA_ONSTACK;
  sigaction(SIGSEGV, &a, 0);
  if (strchr(p, 'o')) { printf("over:"); for (int mb = 1; mb <= 8; mb *= 2) printf(" %ld", thread(over, (void *) inf, (long) mb << 20)); puts(""); }
  if (strchr(p, 'w')) printf("wide: %ld\n", thread(over, (void *) wide, 1L << 20));
  if (strchr(p, 'm')) {
    long v = mapped(); static char stack[65536] __attribute__((aligned(16)));
    int sum = 0, st;
    for (int i = 0; i < 100; i++) thread(nothing, 0, 0);
    printf("mapped: %ld", (mapped() - v) / 64);
    v = mapped();
    for (int i = 0; i < 100; i++) { pid_t c = clone(child, stack + sizeof stack, SIGCHLD, 0); waitpid(c, &st, 0); sum += WEXITSTATUS(st); }
    printf(" %ld %d\n", (mapped() - v) / 64, sum);
  }
  return 0;
}
