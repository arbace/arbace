/* The VM's c282, a finding out of scope (item 202's control): a `const char *` passed to a `char *` parameter discards the
   qualifier, a constraint violation (C23 6.5.2.2p2, 6.5.17.2p1) gcc diagnoses ("discards 'const' qualifier"), an error
   under -pedantic-errors; ci gives no diagnostic (status 0 under -pedantic-errors at c-items-282-1222). */
void g (char *p) { (void) p; }
int main (void) { const char *s = ""; g (s); return 0; }
