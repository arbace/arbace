// cpp-enum-bool-1224: a control: the judge must see the error no line of this file expects.
// std: gnu++23
enum E : bool { F, T }; enum class C : bool { no = false, yes = true }; enum I : int { J, K }; enum X : bool { A = 1, B = 0, D };
E &operator|=(E &a, E b) { return a = (E)(a | b); }

C &operator--(C &a) { return a = C(!(bool)a); }
I operator++(I &a, int) { I b = a; a = (I)(a + 1); return b; }
void f(E e, C c, I i) { e |= T; ++e; --c; i++; e = E{true}; e = E{1}; c = C{0}; }
constexpr E half = (E)0.5; static_assert(half == F);
bool b = T; long p = reinterpret_cast<long>(&b); E q = (E)(p != 0);
