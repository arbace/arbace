_Pragma ("pack (1)") struct P { char c; int i; };
_Pragma ("pack ()")
int main (void) { int r = 0; if (sizeof (struct P) != 5) r |= 4; return r; }
