template <class T> int d() { const T y = 1; return requires { y = 1; }; } int f() { return d<int>(); }
int main() { }
