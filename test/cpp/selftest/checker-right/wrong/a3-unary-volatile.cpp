// cpp-checker-cond-1224 (a32a's z40): -c of a volatile C whose operator int is not volatile has no candidate, [over.match.funcs]/4
// (both compilers refuse it; the checker had taken it in silence)
struct C { operator int() { return 2; } };
int main() { volatile C c; return -c; }
// error: wrong type argument to unary minus
