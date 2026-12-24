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
void *__cxa_allocate_exception(unsigned long n) { abort(); }
void __cxa_throw(void *a, void *b, void (*c)(void *)) { abort(); }
void *_ZTVSt13bad_exception[5];
void *_ZTISt13bad_exception[3];
void _ZNSt13bad_exceptionD1Ev(void *p) { }
void *_ZTVN10__cxxabiv117__class_type_infoE[10];
void *_ZTVN10__cxxabiv120__si_class_type_infoE[10];
void *_ZTVN10__cxxabiv121__vmi_class_type_infoE[10];
void __cxa_pure_virtual(void) { abort(); }
