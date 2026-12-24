// a function of the same name in an outer scope, or another overload, is no first declaration
void m(); void f(int);
struct S { [[noreturn]] void m(); };
struct B { void m(); };
struct D : B { [[noreturn]] void m(); };
struct O { void m() const; [[noreturn]] void m(); };
struct R { void m() &; [[noreturn]] void m() &&; };
namespace N { [[noreturn]] void m(); void g(); }
namespace N { [[noreturn]] void g(); } // { dg-error "first declaration was not" }
[[noreturn]] void N::m() { for (;;); }
[[noreturn]] void f(char);
[[noreturn]] void f(int); // { dg-error "first declaration was not" }
void h() { [[noreturn]] void m(); }
struct F { [[noreturn]] friend void k(F &); };
template <class T> void t(T); template <class T> [[noreturn]] void t(T *);
void w(); namespace Q { using ::w; [[noreturn]] void w(int); }
