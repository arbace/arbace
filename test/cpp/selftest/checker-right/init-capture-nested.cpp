// An init-capture named in a nested lambda: that lambda captures it, by its default or by name, as a variable of the enclosing body
int f(int a) { auto g = [x = a, y = 7] { return [&] { return x * 10 + y; }(); }; auto h = [x = 5, y = 7](auto k) { return [=](auto j) { return y * 100 + x * 10 + j; }(k); }; auto i = [x = 5, y = 7]() mutable { [&y] { y++; }(); return [y] { return y; }() + x; };
  auto d = [x = 5] { return [=] { decltype(x) z = x; return z + sizeof(x); }(); }; return g() + h(1) + i() + (int)d(); }
int main() { return f(5) - 57 - 751 - 13 - 9; }
