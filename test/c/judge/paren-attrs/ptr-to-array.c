int a[3];
int (__attribute__((unused)) *pa)[3] = &a;
int main(void) { return (*pa)[1]; }
