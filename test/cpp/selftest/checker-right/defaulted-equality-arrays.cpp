// cpp-right-1225: a defaulted == over array members in a constant expression, element by element; a const member function whose
// declarator stands in its return type's parentheses, called on a const object (g++ 15.2 compares only the first row of an array of
// arrays in a constant expression, so r3 differs there)
struct E { int n; constexpr bool operator==(const E &o) const { return n % 10 == o.n % 10; } };
struct Q { int a[3]; bool operator==(const Q &) const = default; };
struct R { int a[2][2]; E e[2]; bool operator==(const R &) const = default; };
constexpr Q q1{{1, 2, 3}}, q2{{1, 2, 3}}, q3{{1, 2, 4}};
static_assert(q1 == q2);
static_assert(q1 != q3);
constexpr R r1{{{1, 2}, {3, 4}}, {{5}, {6}}}, r2{{{1, 2}, {3, 4}}, {{15}, {26}}}, r3{{{1, 7}, {3, 4}}, {{5}, {6}}};
static_assert(r1 == r2);
static_assert(!(r1 == r3));
struct A { int a[2]{3, 4}; constexpr const int (&arr() const)[2] { return a; } constexpr int (&arr())[2] { return a; } };
constexpr A a;
static_assert(a.arr()[1] == 4);
