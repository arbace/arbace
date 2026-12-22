/* queue 873: a type name's attribute in va_arg */
int f(int n, ...) { __builtin_va_list a; __builtin_va_start(a, n); n = __builtin_va_arg(a, int __attribute__((unused))); __builtin_va_end(a); return n; }
int main(void) { return f(1, 0); }
