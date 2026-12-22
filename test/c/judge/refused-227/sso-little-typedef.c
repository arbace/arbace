struct S { int i; };
typedef struct S T __attribute__ ((scalar_storage_order ("little-endian")));
int main (void) { T t = { 1 }; return *(unsigned char *) &t != 1; }
