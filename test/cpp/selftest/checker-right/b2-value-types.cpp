template <auto V> int f() { return 0; } template <> int f<1>() { return 1; } template <> int f<true>() { return 2; } template <> int f<'\1'>() { return 3; }
int main() { }
