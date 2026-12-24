template<auto X> int f() { return 1; } template<> int f<5l>() { return 1; } template<> int f<5>() { return 0; } int main() { return f<5>(); }
