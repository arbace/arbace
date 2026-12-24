int main() { int a[3]; volatile int (*z)[4] = &a; } // error: cannot convert
