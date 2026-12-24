int f() { const int y = 1; return requires { y = 1; }; } int main() { } // error: read-only
