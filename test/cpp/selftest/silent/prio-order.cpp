// constructor and destructor priorities against the static object and atexit (a9a3's prio.cpp): the .out g++ 15.2's and
// clang++ 23's (the queue's f.txt)
#include <stdio.h>
extern "C" int atexit(void (*)(void));
struct S { const char *n; S(const char *m) : n(m) { printf("S %s\n", n); } ~S() { printf("~S %s\n", n); } };
S s1("static");
static void ax() { printf("atexit\n"); }
__attribute__((constructor(101))) static void c101() { printf("ctor 101\n"); }
__attribute__((constructor)) static void cdef() { printf("ctor default\n"); }
__attribute__((constructor(65535))) static void c65535() { printf("ctor 65535\n"); }
__attribute__((constructor(200))) static void c200() { printf("ctor 200\n"); }
__attribute__((destructor(101))) static void d101() { printf("dtor 101\n"); }
__attribute__((destructor)) static void ddef() { printf("dtor default\n"); }
__attribute__((destructor(200))) static void d200() { printf("dtor 200\n"); }
__attribute__((destructor(65535))) static void d65535() { printf("dtor 65535\n"); }
__attribute__((destructor(100 + 50))) static void d150() { printf("dtor 150\n"); }
int main() { atexit(ax); printf("main\n"); return 0; }
