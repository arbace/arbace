int b(int (*f)(int));
int m() { return b([](int k) { return k * 2; }); }
int n(int a) { return [a](int k) mutable { return k + a; }(1); }
