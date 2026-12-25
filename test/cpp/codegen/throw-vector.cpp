// va-closures-1225: one of GNU's vectors thrown and caught, by value and by reference, its type_info a __fundamental_type_info of the unit's own;
// refused by name before ("type_info of"). g++ 15.2's output, clang++ 23's too.
extern "C" int printf(const char *, ...);
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static void f(int k) {
  v4si a = {1, 2, 3, 4};
  if (k == 0) throw a + a;
  if (k == 1) throw v4sf{1.5f, 2};
  throw &a;
}
int main() {
  for (int k = 0; k < 3; k++)
    try { f(k); }
    catch (const v4sf &v) { printf("f %g %g\n", v[0], v[1]); }
    catch (v4si v) { printf("i %d %d\n", v[0], v[3]); }
    catch (const v4si *p) { printf("p\n"); }
}
