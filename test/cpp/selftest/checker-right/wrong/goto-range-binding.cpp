struct S { int k; }; int main() { S a[2] = {}; goto L; for (auto [x] : a) { L: ; } return 0; }
// error: jump to label 'L' bypasses the initialization of '__begin'
