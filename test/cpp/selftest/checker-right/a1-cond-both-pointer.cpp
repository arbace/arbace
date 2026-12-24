// cpp-checker-cond-1224 (review, a32a's c11-both-pointer): two classes, each by its conversion to int *
extern "C" int printf(const char *, ...); int b = 1; int g = 6; struct C { operator int *() { return &g; } }; struct E { operator int *() { return 0; } }; int main() { C c; E e; return *(b ? c : e); }
