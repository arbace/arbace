int main() { int i = 0, *p = &i; const int *const *c = &p; return **c; }
