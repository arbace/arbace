// std: gnu++20
// queue 872: conditions of explicit with comments, directives, literals
// text: {:explicit 5}
template <class T> constexpr bool B = sizeof(T) == 4;
struct S { int n;
  explicit(B<char> /* ) */ || false) S(int) : n(0) {}
  explicit(
#if 1
    false
#else
    true
#endif
  ) S(char) : n(0) {}
  explicit(')' == '(') S(long) : n(0) {}
  explicit(8 / 4 == 3) S(short) : n(0) {}
  explicit(sizeof("a b // c") == 1) S(double) : n(0) {}
};
int f(S s) { return s.n; }
int main() { return f(1) + f('c') + f(1L) + f(short(1)) + f(1.0); }
