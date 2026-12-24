// cpp-null-const-1224: a template parameter's zero of any type is a plain value, no null pointer constant ([conv.ptr]/1 since
// CWG 903: an integer literal alone): bool, char, an enumeration, int, long; f(int *) beside f(...) takes f(...) for each, the
// literal 0 alone f(int *); and decltype(nullptr)'s own overload beside int *, by nullptr and by an int * variable
extern "C" int printf(const char *, ...);
enum E { E0 = 0 };
int f(int *) { return 1; }
int f(...) { return 2; }
int n(decltype(nullptr)) { return 3; }
int n(int *) { return 4; }
template <bool B> int tb() { return f(B); }
template <char C> int tc() { return f(C); }
template <E V> int te() { return f(V); }
template <int M> int ti() { return f(M); }
template <long L> int tl() { return f(L); }
template <int M> int tl0() { return f(M + 0); }
int main() {
  int *p = nullptr;
  printf("%d %d %d %d %d %d %d\n", tb<false>(), tc<'\0'>(), te<E0>(), ti<0>(), tl<0>(), tl0<0>(), f(0));
  printf("%d %d\n", n(nullptr), n(p));
}
