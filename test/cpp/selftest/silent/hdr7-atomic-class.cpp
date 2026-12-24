// cpp-headers-7-1224: GNU's generic __atomic_load, __atomic_store, __atomic_exchange and __atomic_compare_exchange of a class
// (std::atomic<S>'s members): of 1, 2, 4 and 8 bytes inline as g++ 15.2 makes them, the _N built-in of the object's size, its
// bytes moved and compared whole -- padding too, as the built-in leaves it (a compare_exchange whose expected value differs from
// the object in its padding alone fails, and writes the object's bytes into the expected value); a constant order and one known
// at run time, the weak form. Before, "__atomic_load of {:k :class ...}".
extern "C" int printf(const char *, ...);
extern "C" void *memset(void *, int, unsigned long);
struct B1 { char a; };
struct alignas(2) B2 { char a, b; };
struct alignas(4) B4 { short a; char b; };
struct alignas(8) P { char c; int i; };
struct alignas(8) Z { int a, b; };
int main() {
  int ord = 5;
  B1 x1{1}, y1{2}, o1;
  __atomic_exchange(&x1, &y1, &o1, 5);
  printf("%d %d one byte\n", o1.a, x1.a);
  B2 x2{1, 2}, y2{3, 4}, r2;
  __atomic_store(&x2, &y2, 3);
  __atomic_load(&x2, &r2, 2);
  printf("%d two bytes\n", r2.a * 10 + r2.b);
  B4 x4{5, 6}, e4{5, 6}, d4{7, 8};
  memset(&x4, 0, sizeof x4); x4.a = 5; x4.b = 6;
  memset(&e4, 0, sizeof e4); e4.a = 5; e4.b = 6;
  bool k4 = __atomic_compare_exchange(&x4, &e4, &d4, true, 5, 5);
  printf("%d %d four bytes\n", k4 ? 1 : 0, x4.a * 10 + x4.b);
  P z, e, d;
  memset(&z, 0, sizeof z); z.c = 1; z.i = 2;
  memset(&e, 0x55, sizeof e); e.c = 1; e.i = 2;
  memset(&d, 0, sizeof d); d.c = 3; d.i = 4;
  bool k1 = __atomic_compare_exchange(&z, &e, &d, false, ord, 2);
  unsigned char pb = ((unsigned char *)&e)[1];
  bool k2 = __atomic_compare_exchange(&z, &e, &d, false, 5, ord == 5 ? 5 : 0);
  printf("%d %d %d %d padding\n", k1 ? 1 : 0, (int)pb, k2 ? 1 : 0, z.c * 10 + z.i);
  Z s{1, 2}, r, n{3, 4};
  __atomic_load(&s, &r, ord);
  __atomic_store(&s, &n, ord);
  Z w{5, 6}, old;
  __atomic_exchange(&s, &w, &old, ord);
  printf("%d %d %d eight bytes\n", r.a * 10 + r.b, old.a * 10 + old.b, s.a * 10 + s.b);
}
