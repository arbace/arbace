#pragma scalar_storage_order little-endian
struct S { int i; };
#pragma scalar_storage_order default
int main (void) { struct S b = { 1 }; return *(unsigned char *) &b != 1; }
