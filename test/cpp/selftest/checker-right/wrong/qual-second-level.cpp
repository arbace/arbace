int main() { int *p = 0; int **pp = &p; const int **q = pp; } // error: cannot convert
