struct S { S(); ~S(); }; int main() { auto f = [] { goto L; S s; L: return 0; }; return f(); }
// error: jump to label 'L' bypasses the initialization of 's'
