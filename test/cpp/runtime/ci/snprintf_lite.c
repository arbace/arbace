// CX8 (doc/llvm/LOWER.md §11): libstdc++'s __gnu_cxx::__snprintf_lite (src/c++11/snprintf_lite.cc) for ci, in C. Written when
// ci's va_list was one pointer and the lowered original, which reads its va_list by x86-64's __va_list_tag fields (gp_offset,
// reg_save_area) inline, as clang's -O0 IR does, read garbage (std::out_of_range's formatted message: bitset::test,
// basic_string::at). Since after-tag 276 ci's va_list is x86-64's struct (doc/c/SPEC.md §7.9) and such reads are served; this
// override is kept. The lowered callers pass the va_list itself (LOWER.md §7), which vsnprintf takes. libstdc++'s formats here
// are %s, %zu and %% (its __throw_*_fmt), which vsnprintf writes alike; a message longer than the buffer is cut (the original
// throws; its callers size the buffer). Linked from the ci overrides library before the runtime (bin/cppi runtime-ci).
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

int _ZN9__gnu_cxx15__snprintf_liteEPcmPKcP13__va_list_tag(char *buf, size_t n, const char *fmt, va_list ap)
{
  int r = vsnprintf(buf, n, fmt, ap);
  return r < 0 || (size_t)r < n ? r : (int)n - 1;
}
