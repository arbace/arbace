/* queue 873: a nameless parameter's attribute after its specifiers, before its declarator */
void f(int __attribute__((unused)) [3]);
void g(int __attribute__((unused)) (*)(int), char __attribute__((unused)) *);
int main(void) { return 0; }
