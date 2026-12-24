struct S { int k = 0; void n() volatile { k = 1; } void m() volatile { n(); this->n(); int x = k; (void)x; } }; int main() { volatile S v; v.m(); return v.k; }
