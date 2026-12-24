struct V { virtual void f(); }; int main() { goto L; V s; L: return 0; }
// error: jump to label 'L' bypasses the initialization of 's'
