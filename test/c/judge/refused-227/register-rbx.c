int main (void) { register int r __asm__ ("rbx") = 5; r += 2; return r != 7; }
