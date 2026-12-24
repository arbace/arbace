// cpp-span-assign-1224: a const member's object that is not const binds a reference, no worse than a parameter by value: the member goes
// before the template; m takes the rvalue's; the last is g++'s extension (clang++ calls it ambiguous)
extern "C" int printf(const char *, ...);
struct S { int v; int operator+(const S &) const { return 1; } bool operator==(const S &) const { return true; } };
template<class T> int operator+(T, T) { return 2; }
template<class T> bool operator==(T, T) { return false; }
struct R { int v; int operator+(const R &) const { return 1; } };
int operator+(R &&, const R &) { return 2; }
struct Q { int v; int operator+(const Q &) const { return 1; } };
int operator+(Q &, const Q &) { return 2; }
struct N { int v; int operator+(const N &) const { return 1; } };
int operator+(const N &, const N &) { return 2; }
struct K { int v; int operator+(long) { return 1; } int operator-(long) const & { return 1; } }; // no ref-qualifier: K&& is no better than the object
template<class T> int operator+(K &&, T) { return 2; }
int operator-(K &&, long) { return 2; }
S s{1}, t{2}; const S cs{1}; R r{1}; Q q{1}; const Q cq{1}; N n{1};
int main() { printf("%d%d%d %d%d %d%d %d%d %d %d%d\n", s + t, cs + t, S{3} + t, s == t, cs == t, r + r, R{1} + r, q + q, cq + q, n + n, K{1} + 1L, K{1} - 1L); }
