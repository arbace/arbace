static double roundeven (double x) { return x + 1; }
int main (void) { volatile double d = 2.5; return (int) __builtin_roundeven (d); }
