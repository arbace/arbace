// A member class defined outside its class template names itself, and its class with the two names swapped (32 for 16, silently).
extern "C" int printf(const char *, ...);
template <class T, class U> struct V { struct Two; struct One; struct Sw; T t; U u; };
template <class A, class B> struct V<A, B>::Two { A a[3]; Two *next; Two() : next(this) {} Two(const Two &) = default; int k() { Two c(*this); return (c.next == this) * sizeof(Two); } };
template <class T, class U> struct V<T, U>::One { U u; One *next; One &me() { return *this; } };
template <class U, class T> struct V<U, T>::Sw { V<U, T> *own; V<T, U> *other; U a; T b[2]; int f() { return sizeof(*own) * 100 + sizeof(U) * 10 + sizeof(b) + sizeof(other->t); } };
int main() { V<char, long>::Two t; V<char, long>::One o; V<char, short>::Sw s; o.next = &o; printf("%d %d %d %d\n", t.k(), &o.next->me() == &o, (int)sizeof(o), s.f()); }
