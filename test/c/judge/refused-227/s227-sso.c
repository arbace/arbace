struct __attribute__ ((scalar_storage_order ("big-endian"))) BE { int i; };
int main (void) { int r = 0; struct BE b = { 1 }; if (*(unsigned char *) &b != 0) r |= 8; return r; }
