template <class T> extern int v; template <class T> int v = [] { int T = 1; return T; }(); int main() { } // error: shadows template parameter
