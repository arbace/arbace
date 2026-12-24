int f() { const int y = 1; y = 2; return requires { y; }; } int main() { } // error: read-only
