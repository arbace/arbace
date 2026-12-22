extern int ug;
int main (void) { extern int ug __attribute__ ((weak)); return &ug != 0; }
