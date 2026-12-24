// cpp-checker-cond-1224 (review, a32a's q4-derived-const-base): a derived lvalue beside a const base: const B lvalue
extern "C" int printf(const char *, ...); template <class T, class U> constexpr bool same = __is_same(T, U); int b = 1; struct B { int v; }; struct D : B { }; int main() { D d{{3}}; const B a{4}; static_assert(same<decltype(b ? d : a), const B &>); return (b ? d : a).v; }
