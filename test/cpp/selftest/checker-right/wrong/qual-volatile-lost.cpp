int main() { int *p = 0; int **pp = &p; int *volatile *v = pp; int **w = v; } // error: cannot convert
