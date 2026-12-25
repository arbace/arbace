// &M::f of a set whose member template comes before its function, the target's type choosing ([over.over]/1-2)
struct M { template <class T> int f(T) { return 5; } int f(long) { return 6; } template <class T> int g(T) const noexcept { return 7; } int g(long) const { return 8; } };
int (M::*m1)(long) = &M::f; int (M::*m2)(int) = &M::f; int (M::*m3)(int) const = &M::g; int (M::*m4)(int) const noexcept = &M::g; int (M::*m5)(long) const = &M::g;
int main() { M m; return (m.*m1)(0) + (m.*m2)(0) + (m.*m3)(0) + (m.*m4)(0) + (m.*m5)(0) - 33; }
