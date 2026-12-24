int main() { int a[2] = {}; goto L; for (int x : a) { L: ; } return 0; }
// error: jump to label 'L' bypasses the initialization of '__begin'
