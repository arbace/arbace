#include <stdlib.h>
#ifndef OWN_ALLOC // the program defines them itself (std-alloc-*)
void *_Znwm(unsigned long n) { return malloc(n ? n : 1); }
void *_Znam(unsigned long n) { return malloc(n ? n : 1); }
void _ZdlPv(void *p) { free(p); }
void _ZdlPvm(void *p, unsigned long n) { free(p); }
void _ZdaPv(void *p) { free(p); }
void _ZdaPvm(void *p, unsigned long n) { free(p); }
#endif
int __cxa_guard_acquire(long long *g) { return *(char *)g == 0; }
void __cxa_guard_release(long long *g) { *(char *)g = 1; }
void __cxa_guard_abort(long long *g) { }
void _ZSt9terminatev(void) { abort(); }
void _ZSt10unexpectedv(void) { abort(); }
void *__cxa_begin_catch(void *p) { abort(); }
void __cxa_end_catch(void) { abort(); }
void *__cxa_allocate_exception(unsigned long n) { return malloc(n); } // (its constructor runs: throw-moves)
void __cxa_throw(void *a, void *b, void (*c)(void *)) { abort(); }
void *_ZTVSt13bad_exception[5];
void *_ZTISt13bad_exception[3];
void _ZNSt13bad_exceptionD1Ev(void *p) { }
void *_ZTVN10__cxxabiv117__class_type_infoE[10];
void *_ZTVN10__cxxabiv120__si_class_type_infoE[10];
void *_ZTVN10__cxxabiv121__vmi_class_type_infoE[10];
void __cxa_pure_virtual(void) { abort(); }
// what a program names and does not run, or only passes on, C's link asking for each (cx2-assert-1225): the unit's handle, a downcast's calls, the throws' of the headers
void *__dso_handle;
void __cxa_deleted_virtual(void) { abort(); }
void __cxa_bad_cast(void) { abort(); }
void *__dynamic_cast(const void *p, const void *from, const void *to, long hint) { abort(); }
void __cxa_free_exception(void *p) { abort(); }
void _ZSt17__throw_bad_allocv(void) { abort(); }
void _ZSt20__throw_length_errorPKc(const char *m) { abort(); }
void _ZSt19__throw_logic_errorPKc(const char *m) { abort(); }
void _ZSt28__throw_bad_array_new_lengthv(void) { abort(); }
void *_ZTVSt9exception[5];
void *_ZTISt9exception[2];
void _ZNSt9exceptionD2Ev(void *p) { }
void _ZSt21__glibcxx_assert_failPKciS0_S0_(const char *f, int l, const char *g, const char *c) { abort(); }
// a thread's thread-local objects, destroyed last first at its end, main's by exit: as libsupc++'s atexit_thread.cc has it on musl
#include <pthread.h>
static _Thread_local struct el { void (*f)(void *); void *a; struct el *next; } *els;
static pthread_key_t el_key;
static void el_run(void *p) { while (els) { struct el e = *els; free(els); els = e.next; e.f(e.a); } }
static void el_exit(void) { el_run(0); }
static void el_init(void) { pthread_key_create(&el_key, el_run); atexit(el_exit); }
int __cxa_thread_atexit(void (*f)(void *), void *a, void *dso) {
  static pthread_once_t once = PTHREAD_ONCE_INIT;
  pthread_once(&once, el_init); pthread_setspecific(el_key, &el_key);
  struct el *e = malloc(sizeof *e); if (!e) return -1;
  *e = (struct el){f, a, els}; els = e; return 0;
}
// libsupc++'s type infos of the fundamental types, of a pointer to one and to a const one (fundamental_type_info.cc): named, never read
#define TI(t) void *_ZTI##t[2]; void *_ZTIP##t[4]; void *_ZTIPK##t[4];
TI(v) TI(b) TI(c) TI(a) TI(h) TI(w) TI(Du) TI(Ds) TI(Di) TI(s) TI(t) TI(i) TI(j) TI(l) TI(m) TI(x) TI(y) TI(n) TI(o) TI(f) TI(d) TI(e) TI(g) TI(Dn)
