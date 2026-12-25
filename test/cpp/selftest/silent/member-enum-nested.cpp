extern "C" int printf(const char *, ...); struct T { char c[40]; };
template <class T> struct O { struct In { enum E : unsigned char; }; };
template <class T> struct O<T *> { enum E : int; };
template <class A> enum O<A>::In::E : unsigned char { a = sizeof(A), b = sizeof(T) };
template <class A> enum O<A *>::E : int { a = sizeof(A) + 100 };
int main() { printf("%d %d %d\n", (int)O<short>::In::b, (int)O<short>::In::a, (int)O<char *>::a); }
