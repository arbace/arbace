struct f3 { float x, y, z; }; struct f3 c_f3(struct f3 a, int k) { a.x += k; return a; } int main(void) { extern int x_run(void); return x_run(); }
