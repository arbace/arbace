// cpp-goto-1224: past an array of a class with a destructor (g++ and clang++ refuse it; past one such object g++ does not)
struct A { int k; ~A() { k = 0; } }; int main() { goto L; A b[2]; L: b[0].k = 5; return b[0].k; }
