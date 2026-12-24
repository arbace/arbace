// cpp-checker-cond-1224 (a32a's z13, z38): -c of operator int() beside operator int() const is the non-const one's, and of
// operator int() & beside operator int() && the & one's for an lvalue (both compilers; [over.ics.rank]/3.2.6 and /3.2.3)
struct C { operator int() { return 1; } operator int() const { return 2; } };
struct R { operator int() & { return 3; } operator int() && { return 4; } };
int main() { C c; R r; return -c + -r + -R(); }
