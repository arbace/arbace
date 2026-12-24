// cpp-late-init-1224: a constexpr function template's specialization is evaluated where it is asked ([temp.inst]/5): a class defined later is
// incomplete in its body too; a friend defined in a class after a declaration outside has the whole class (libstdc++'s __throw_bad_variant_access).
extern "C" int printf(const char *, ...);
struct S; template <class T> constexpr int cz() { return requires { sizeof(T); } ? 1 : 0; } int k = cz<S>(); struct S { int a; };
int fr(int); class V { int v; V(int x) : v(x) {} friend int fr(int x) { return V(x).get(); } int get() const { return v + b; } int b = 2; }; int m = fr(3);
struct O { struct I; char c[3]; }; struct O::I { int x[5]; int g() { return sizeof(O) * 100 + sizeof(I); } friend int fo(I) { return sizeof(I); } }; int o = O::I().g() + fo(O::I());
int main() { printf("%d %d %d\n", k, m, o); }
