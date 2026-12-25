extern "C" int printf(const char *, ...);
struct T { char c[40]; };
template <class T> struct V { enum E : int; };
template <class A> enum V<A>::E : int { a = sizeof(A), b = sizeof(T) };
int main() { printf("%d %d\n", (int)V<short>::a, (int)V<short>::b); }
