// An overload set holding a noexcept function template given to a pointer to noexcept function ([over.over]/1-2 with [conv.fctptr]/1): the
// template's specialization deduced for the target, not the non-template of another type (a32a's reading; both compilers take it)
template <class T> int s(T) noexcept { return 1; } int s(long) { return 2; }
int call(int (*f)(int) noexcept) { return f(1); }
struct K { template <class T> static int m(T) noexcept { return 3; } static int m(long) { return 4; } };
int main() { int (*p)(int) noexcept = s; int (*q)(int) noexcept = &s; int (*r)(long) = s; return p(1) + q(1) + r(2) + call(s) + call(&s) + call(K::m) + call(&K::m); }
