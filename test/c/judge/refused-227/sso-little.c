struct __attribute__ ((scalar_storage_order ("little-endian"))) LE { int i; };
struct [[gnu::scalar_storage_order ("little-endian")]] LE2 { short s; };
int main (void) { int r = 0; struct LE b = { 1 }; struct LE2 c = { 1 }; if (*(unsigned char *) &b != 1) r |= 8; if (*(unsigned char *) &c != 1) r |= 4; return r; }
