int f (int x) { return x + 1; }
#error stop
int main () { return f (1) - 2; }
