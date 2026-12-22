void f (void) { extern int x; }
enum { x = 1 };
int main (void) { return x - 1; }
