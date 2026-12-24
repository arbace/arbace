int main() { int *a[2] = {}; int *const (*q)[2] = &a; int *(*r)[2] = &a; return q != r; }
