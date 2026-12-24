template <auto V> int f() { return 0; } template <> int f<1>() { return 1; } template <> int f<1>() { return 2; } int main() { } // error: redefinition of the explicit specialization 'f'
