// cpp-checker-cond-1224 (review, a32a's u5-deref-void): operator void *, then * of a void * ([expr.unary.op]/1)
extern "C" int printf(const char *, ...); int b = 1; struct C { operator void *() { return 0; } }; int main() { C c; *c; return 0; }
// error: a void *, no pointer to an object type
