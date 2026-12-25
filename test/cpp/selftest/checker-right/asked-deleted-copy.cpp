struct NC { NC() {} NC(const NC &) = delete; }; struct H1 { NC n; }; int f() { return __is_constructible(H1, const H1 &); }
int main() { }
