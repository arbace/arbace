struct D { int a; ~D(); }; int main() { goto L; D s[2]; L: return 0; }
// error: jump to label 'L' bypasses the initialization of 's'
