struct I { int a = 4; }; int main() { goto L; I s; L: return s.a; }
// error: jump to label 'L' bypasses the initialization of 's'
