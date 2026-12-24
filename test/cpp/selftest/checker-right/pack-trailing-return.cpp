template <class T> T &&fw(T &t); int cn(int); template <class... As> auto f1(As &&...as) -> decltype(cn(fw<As>(as)...)) { return cn(fw<As>(as)...); } int f() { return f1(1); }
int main() { }
