// cpp-checker-cond-1224 (review, a32a's s1-two-pointers): operator int * beside operator const int * () const: the non-const one for a non-const object
extern "C" int printf(const char *, ...); int b = 1; int g[2] = {5, 6}; struct C { operator int *() { return g; } operator const int *() const { return g; } }; int main() { C c; return c[1]; }
