static int x;
static void init (void) { x = 7; }
__attribute__ ((section (".init_array"), used)) static void (*p) (void) = init;
int main (void) { return x != 7; }
