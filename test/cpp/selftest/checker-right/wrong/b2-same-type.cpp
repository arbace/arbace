template <class T> int f() { return 0; } template <> int f<int>() { return 1; } template <> int f<int>() { return 2; } int main() { } // error: redefinition of the explicit specialization 'f'
