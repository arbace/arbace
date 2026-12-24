// typeid and throw of a pointer to member, `&D::m` too: its name, its equality, a handler of a qualification conversion, a noexcept
// member's by its type without it ([expr.typeid], [except.handle]/3); __pointer_to_member_type_info, Itanium C++ ABI 2.9.5.
extern "C" int printf(const char *, ...);
#include <typeinfo>
struct D { int m(int) const { return 1; } int n() { return 2; } void e() noexcept {} int d; const char *c; };
template <class T> bool is(const std::type_info &t) { return typeid(T) == t; }
int main() {
  const std::type_info *a[] = {&typeid(&D::m), &typeid(&D::n), &typeid(&D::e), &typeid(&D::d), &typeid(&D::c), &typeid(const int D::*)};
  for (auto *t : a) printf("%s %d%d%d\n", t->name(), is<int D::*>(*t), is<void (D::*)()>(*t), is<int (D::*)(int) const>(*t));
  try { throw &D::m; } catch (int (D::*p)() const) { printf("wrong\n"); } catch (int (D::*p)(int) const) { D d; printf("m %d\n", (d.*p)(1)); }
  try { throw &D::d; } catch (int *) { printf("wrong\n"); } catch (const int D::*p) { D d; d.d = 4; printf("d %d\n", d.*p); }
  try { throw &D::e; } catch (void (D::*p)()) { printf("e\n"); }
}
