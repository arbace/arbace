int main() { bool b = true; int *p = 0; int **pp = &p; long **q = 0; b ? pp : q; } // error: distinct pointer types
