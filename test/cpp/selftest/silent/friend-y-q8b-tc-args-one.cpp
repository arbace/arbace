// cpp-friends-2-1224, a80665d's q8b: a type-constraint's arguments as written, Sm<char> T another head than Sm<int> T ([temp.over.link]/6): the friend another template
// g++ 15.2 and clang++ 23 print "0".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a type-constraint's arguments: the friend Sm<char> T declares another template, not Sm<int> T's f, which f(C()) calls (expected 0)
template<class T, class U> concept Sm = sizeof(T) == sizeof(U);
class C;
template<Sm<int> T> int f(T);
class C { int p = 1; template<Sm<char> T> friend int f(T); };
template<Sm<int> T> int f(T t) { return requires { t.p; }; }
int main() { out(f(C())); }
