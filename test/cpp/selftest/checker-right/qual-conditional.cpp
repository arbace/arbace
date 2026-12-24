int main() { bool b = true; int *p = 0; int **pp = &p; const int *const *c = pp; auto r = b ? pp : c; return *r != nullptr; }
