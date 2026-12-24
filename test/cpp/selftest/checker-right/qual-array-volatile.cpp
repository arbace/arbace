int a[3]; int (*q)[3] = &a; volatile int (*z)[3] = &a;
int main() { }
