// cpp-headers-7-1224: an array's braced functional cast, `AS{S(3), S(4)}` of `typedef S AS[2]` and `A{...}` of `using A = int[]`
// ([expr.type.conv]/2, a prvalue of the array type list-initialized, its bound the list's count when omitted), discarded, bound to a
// reference (its lifetime extended) and to a parameter: both compilers' output (main's runs, 2026-12-24). Before, "a braced
// functional cast of a scalar type with 2 elements", cpp-headers-6-1224's limit.
extern "C" int printf(const char *, ...);
int n; struct S { int k; S(int k) : k(k) {} S(const S &o) : k(o.k) {} ~S() { n = n * 10 + k; } }; typedef S AS[2]; using A = int[];
int own(const S (&a)[2]) { return a[0].k * 10 + a[1].k; } int sum(const int (&a)[3]) { return a[0] + a[1] + a[2]; }
int main() {
  (void)AS{S(3), S(4)}; printf("%d discarded\n", n); n = 0;
  { const AS &r = AS{S(5), S(6)}; printf("%d %d extended\n", r[1].k, n); } printf("%d after\n", n); n = 0;
  printf("%d bound\n", own(AS{S(7), S(8)})); printf("%d after\n", n); n = 0;
  printf("%d ints %d\n", sum(A{1, 2, 3}), (int)sizeof(A{1, 2, 3, 4}));
}
