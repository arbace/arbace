unsigned cmp(const void *p, const void *q) { int x = *(const int *)p, y = *(const int *)q; return x < y ? 4294967295u : x > y; }
