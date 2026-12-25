// cpp-friends-2-1224, a80665d's q8: a type-constraint's arguments, Sm<char> T not Sm<int> T, the friend the other template; g++ 15.2 and
// clang++ 23 print "0". Ours refuses the call by name (overload: no viable candidate among the two templates declared twice).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a type-constraint's arguments: Sm<char> T is not Sm<int> T, the friend is the other template (expected 0)
template<class T, class U> concept Sm = sizeof(T) == sizeof(U);
class C;
template<Sm<int> T> int f(T);
template<Sm<char> T> int f(T);
class C { int p = 1; template<Sm<char> T> friend int f(T); };
template<Sm<int> T> int f(T t) { return requires { t.p; }; }
template<Sm<char> T> int f(T t) { return requires { t.p; }; }
int main() { out(f(C())); }
