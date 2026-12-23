/* ci-run verdict: exit 0. GNU's ++ and -- of a vector, each lane's, beyond vec-incdec.c: unsigned char and short lanes that
   wrap, a float vector's postfix, a long long lane's overflow to its minimum, a struct member through a pointer, prefix on a
   member, a volatile vector's postfix, and an array element whose index has its own side effect (evaluated once). The
   c-left-rows review's probe of row 18 (rv-c-left-rows' rvclr-vec.c, gcc 15.2's run on x86-64 Linux 7.3.9 for each value).
   Checks itself. */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
typedef unsigned char u8v __attribute__((vector_size(16)));
typedef unsigned u32v __attribute__((vector_size(16)));
typedef float v4f __attribute__((vector_size(16)));
typedef long long v2l __attribute__((vector_size(16)));
typedef short v8s __attribute__((vector_size(16)));
struct S { int k; u32v v; };
int main(void) {
  u8v a = {0, 1}; u8v ao = a--;
  want("u8 a-- lane 0", a[0], 255); want("u8 a-- lane 1", a[1], 0); want("u8 a-- old", ao[0], 0);
  u32v b = {0, 5}; --b;
  want("u32 --b lane 0", b[0], 4294967295ll); want("u32 --b lane 1", b[1], 4);
  v4f f = {0.5f, -1.5f}; v4f fo = f++;
  want("float f++ lane 0 (x2)", (long long)(f[0] * 2), 3); want("float f++ lane 1 (x2)", (long long)(f[1] * 2), -1);
  want("float f++ old (x2)", (long long)(fo[0] * 2), 1);
  v2l l = {0x7fffffffffffffffLL, -1}; ++l;
  want("long ++l lane 0 is the minimum", l[0] == (long long)0x8000000000000000ULL, 1); want("long ++l lane 1", l[1], 0);
  v8s s = {-32768}; s--;
  want("short s--", s[0], 32767);
  struct S st = {1, {7, 8}}; struct S *ps = &st; u32v so = ps->v++;
  want("member ps->v++", st.v[0], 8); want("member ps->v++ old", so[0], 7);
  ++st.v;
  want("member ++st.v", st.v[1], 10);
  volatile u32v w = {1}; u32v wo = w--;
  want("volatile w--", w[0], 0); want("volatile w-- old", wo[0], 1);
  u32v arr[2] = {{1}, {2}}; int i = 0; arr[i++]++;
  want("arr[i++]++ arr[0]", arr[0][0], 2); want("arr[i++]++ arr[1]", arr[1][0], 2); want("arr[i++]++ i", i, 1);
  return bad;
}
