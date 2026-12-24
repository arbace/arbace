int main() { int a[3]; int *b[3]; const int *(*q)[3] = &b; } // error: cannot convert
