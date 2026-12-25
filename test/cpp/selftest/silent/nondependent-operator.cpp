// cpp-lookup-late-2-1225 (a32a's reading): and an operator
extern "C" int printf(const char *, ...);
struct A {}; struct B : A {}; int operator+(A, A) { return 1; } int operator-(A) { return 1; } template <class T> int t1(T) { return B{} + B{}; } template <class T> int t2(T) { B b; return b + b; } template <class T> int t3(T) { return -B{}; } int nt() { return B{} + B{}; }
int operator+(B, B) { return 2; } int operator-(B) { return 2; } int main() { printf("%d %d %d %d\n", t1(0), t2(0), t3(0), nt()); }
