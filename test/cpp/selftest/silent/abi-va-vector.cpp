// c-va-align-cx-1224: GNU's vectors, classes of them and empty classes through ... and by value, as the psABI's 3.2.3 classes have them: in %xmm registers or
// on the stack at their own alignment, where g++ 15.2 and clang++ 23.1.5 pass them, whose output this is. They had been [N x i8], an integer
// argument a byte: after one long, ci's va_arg read 145600 for 134567 (first line). An empty class takes no slot; it had been refused.
#include <stdarg.h>
#include <stdio.h>
typedef float __m128 __attribute__((__vector_size__(16), __may_alias__));
typedef long long __m128i __attribute__((__vector_size__(16), __may_alias__));
typedef long v2l __attribute__((vector_size(16)));
typedef float v2f __attribute__((vector_size(8)));
typedef int v2i __attribute__((vector_size(8)));
typedef char v4c __attribute__((vector_size(4)));
typedef short v1s __attribute__((vector_size(2)));
typedef long v1l __attribute__((vector_size(8)));
typedef double v1d __attribute__((vector_size(8)));
typedef long v4l __attribute__((vector_size(32)));
typedef __int128 v1q __attribute__((vector_size(16)));
typedef long v8l __attribute__((vector_size(64)));
struct V { v2l a; }; struct F { v2f a; }; struct FI { v2f a; int b; }; struct F2 { v2f a, b; }; struct C { v4c a; }; struct V4 { v4l a; int z; }; struct W { long k; v2l a; }; struct D1 { v1d a; }; union U { v2l a; long b; }; struct CC { int i; v4c a; float f; };
template <class E> static E el(const void *p, int i) { return ((const E *)p)[i]; }
struct Z {}; struct alignas(16) ZA {};
static void show(const char *f, va_list ap) {
  for (; *f; ++f) switch (*f) {
    case 'l': printf(" %ld", va_arg(ap, long)); break;
    case 'd': printf(" %g", va_arg(ap, double)); break;
    case 'a': { v2l v = va_arg(ap, v2l); printf(" a%ld,%ld", el<long>(&v, 0), el<long>(&v, 1)); break; }
    case 'b': { v2f v = va_arg(ap, v2f); printf(" b%g,%g", el<float>(&v, 0), el<float>(&v, 1)); break; }
    case 'c': { v2i v = va_arg(ap, v2i); printf(" c%d,%d", el<int>(&v, 0), el<int>(&v, 1)); break; }
    case 'e': { v4c v = va_arg(ap, v4c); printf(" e%d,%d", el<char>(&v, 0), el<char>(&v, 3)); break; }
    case 'f': { v1s v = va_arg(ap, v1s); printf(" f%d", el<short>(&v, 0)); break; }
    case 'g': { v1l v = va_arg(ap, v1l); printf(" g%ld", el<long>(&v, 0)); break; }
    case 'h': { v1d v = va_arg(ap, v1d); printf(" h%g", el<double>(&v, 0)); break; }
    case 'i': { v4l v = va_arg(ap, v4l); printf(" i%ld,%ld", el<long>(&v, 0), el<long>(&v, 3)); break; }
    case 'j': { v1q v = va_arg(ap, v1q); printf(" j%ld", (long)el<__int128>(&v, 0)); break; }
    case 'k': { v8l v = va_arg(ap, v8l); printf(" k%ld,%ld", el<long>(&v, 0), el<long>(&v, 7)); break; }
    case 'm': { __m128 v = va_arg(ap, __m128); printf(" m%g,%g", el<float>(&v, 0), el<float>(&v, 3)); break; }
    case 'n': { __m128i v = va_arg(ap, __m128i); printf(" n%lld,%lld", el<long long>(&v, 0), el<long long>(&v, 1)); break; }
    case 'V': { V v = va_arg(ap, V); printf(" V%ld,%ld", el<long>(&v.a, 0), el<long>(&v.a, 1)); break; }
    case 'F': { F v = va_arg(ap, F); printf(" F%g,%g", el<float>(&v.a, 0), el<float>(&v.a, 1)); break; }
    case 'I': { FI v = va_arg(ap, FI); printf(" I%g,%g,%d", el<float>(&v.a, 0), el<float>(&v.a, 1), v.b); break; }
    case '2': { F2 v = va_arg(ap, F2); printf(" 2%g,%g", el<float>(&v.a, 0), el<float>(&v.b, 1)); break; }
    case 'C': { C v = va_arg(ap, C); printf(" C%d,%d", el<char>(&v.a, 0), el<char>(&v.a, 3)); break; }
    case '4': { V4 v = va_arg(ap, V4); printf(" 4%ld,%ld,%d", el<long>(&v.a, 0), el<long>(&v.a, 3), v.z); break; }
    case 'W': { W v = va_arg(ap, W); printf(" W%ld,%ld", v.k, el<long>(&v.a, 1)); break; }
    case 'D': { D1 v = va_arg(ap, D1); printf(" D%g", el<double>(&v.a, 0)); break; }
    case 'X': { CC v = va_arg(ap, CC); printf(" X%d,%d,%g", v.i, el<char>(&v.a, 2), v.f); break; }
    case 'Z': { Z z = va_arg(ap, Z); (void)z; printf(" Z"); break; }
    case 'z': { ZA z = va_arg(ap, ZA); (void)z; printf(" z"); break; }
  }
  puts("");
}
void p(const char *f, ...) { va_list ap; va_start(ap, f); show(f, ap); va_end(ap); }
template <class T> void row(char c, T t) {
  char f[] = "l?l?ldddddd?l?llll?l"; for (char &x : f) if (x == '?') x = c;
  p(f, 1L, t, 2L, t, 3L, .5, 1.5, 2.5, 3.5, 4.5, 5.5, t, 4L, t, 5L, 6L, 7L, 8L, t, 9L);
}
#define NAMED(T, E) static T T##_n(long a, T v, double d, T w, int i) { if (a != 1 || d != 2.5 || i != 7) puts("bad"); return i ? w : v; } static void T##_t(T v, T w) { T r = T##_n(1, v, 2.5, w, 7); printf(#T " %ld\n", (long)(E)); }
NAMED(v2l, el<long>(&r, 1)) NAMED(v2f, el<float>(&r, 1)) NAMED(v2i, el<int>(&r, 1)) NAMED(v4c, el<char>(&r, 1)) NAMED(v1s, el<short>(&r, 0)) NAMED(v1l, el<long>(&r, 0)) NAMED(v1d, el<double>(&r, 0)) NAMED(v4l, el<long>(&r, 3)) NAMED(v1q, el<__int128>(&r, 0)) NAMED(v8l, el<long>(&r, 7)) NAMED(V, el<long>(&r.a, 1)) NAMED(F, el<float>(&r.a, 1)) NAMED(FI, r.b) NAMED(F2, el<float>(&r.b, 1)) NAMED(C, el<char>(&r.a, 3)) NAMED(V4, el<long>(&r.a, 3)) NAMED(W, el<long>(&r.a, 1)) NAMED(D1, el<double>(&r.a, 0)) NAMED(U, r.b) NAMED(CC, el<char>(&r.a, 3))
struct E { long a, b; };
static long vf(int n, ...) {
  va_list ap; va_start(ap, n);
  long a = va_arg(ap, long); v2l v = va_arg(ap, v2l); long b = va_arg(ap, long); E e = va_arg(ap, E); va_end(ap);
  return ((((a * 10 + el<long>(&v, 0)) * 10 + el<long>(&v, 1)) * 10 + b) * 10 + e.a) * 10 + e.b;
}
int main() {
  printf("%ld\n", vf(0, 1L, (v2l){3, 4}, 5L, E{6, 7}));
  row('a', (v2l){3, 4}); row('b', (v2f){3, 4}); row('c', (v2i){3, 4}); row('e', (v4c){3, 4, 5, 6}); row('f', (v1s){3}); row('g', (v1l){3}); row('h', (v1d){3});
  row('i', (v4l){3, 4, 5, 6}); row('j', (v1q){3}); row('k', (v8l){3, 4, 5, 6, 7, 8, 9, 10}); row('m', (__m128){3, 4, 5, 6}); row('n', (__m128i){3, 4});
  row('V', V{(v2l){3, 4}}); row('F', F{(v2f){3, 4}}); row('I', FI{(v2f){3, 4}, 5}); row('2', F2{(v2f){3, 4}, (v2f){5, 6}}); row('C', C{(v4c){3, 4, 5, 6}}); row('4', V4{(v4l){3, 4, 5, 6}, 7}); row('W', W{2, (v2l){3, 4}});
  row('D', D1{(v1d){3}}); row('X', CC{3, (v4c){4, 5, 6, 7}, 8}); row('Z', Z{}); row('z', ZA{});
  v2l_t((v2l){1, 2}, (v2l){3, 4}); v2f_t((v2f){1, 2}, (v2f){3, 4}); v2i_t((v2i){1, 2}, (v2i){3, 4}); v4c_t((v4c){1, 2, 3, 4}, (v4c){5, 6, 7, 8}); v1s_t((v1s){1}, (v1s){2}); v1l_t((v1l){1}, (v1l){2}); v1d_t((v1d){1}, (v1d){2}); v4l_t((v4l){1, 2, 3, 4}, (v4l){5, 6, 7, 8}); v1q_t((v1q){1}, (v1q){2}); v8l_t((v8l){1}, (v8l){1, 2, 3, 4, 5, 6, 7, 8});
  V_t(V{(v2l){1, 2}}, V{(v2l){3, 4}}); F_t(F{(v2f){1, 2}}, F{(v2f){3, 4}}); FI_t(FI{(v2f){1, 2}, 3}, FI{(v2f){3, 4}, 5}); F2_t(F2{(v2f){1, 2}, (v2f){3, 4}}, F2{(v2f){5, 6}, (v2f){7, 8}}); C_t(C{(v4c){1, 2, 3, 4}}, C{(v4c){5, 6, 7, 8}}); V4_t(V4{(v4l){1, 2, 3, 4}, 5}, V4{(v4l){6, 7, 8, 9}, 1}); W_t(W{1, (v2l){2, 3}}, W{4, (v2l){5, 6}}); D1_t(D1{(v1d){1}}, D1{(v1d){2}}); U_t(U{(v2l){1, 2}}, U{(v2l){3, 4}}); CC_t(CC{1, (v4c){2, 3, 4, 5}, 6}, CC{7, (v4c){8, 9, 10, 11}, 12});
}
