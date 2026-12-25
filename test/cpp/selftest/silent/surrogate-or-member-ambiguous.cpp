// cpp-dep-bases-1225 (main's program): operator()(X), X by X(int), beside a surrogate int(long): the member's object, the surrogate's argument
// converts better, [over.call.object]/2 with [over.match.best]: ambiguous to g++ 15.2 and clang++; ours had called the member
extern "C" int printf(const char *, ...);
struct X { X (int) {} }; typedef int (*FL)(long); int fl (long) { return 2; }
struct F { int operator() (X) { return 15; } operator FL () { return fl; } };
int main() { F f; printf("%d\n", f (1)); }
