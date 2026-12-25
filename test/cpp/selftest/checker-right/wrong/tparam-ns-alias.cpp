namespace N { } template <class T> void g() { namespace T = N; } int main() { g<int>(); } // error: shadows template parameter
