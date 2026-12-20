// std: gnu++20
// queue 872: a class with several bases and its declarators are one group; an access specifier ends at its :, before a kept text or a
// directive too
// text: {:unaccounted 2, :overlap 2}
struct A { int a; }; struct B { }; namespace n { struct N { }; }
struct T1 : public A { } t1;
struct T2 : public A, private B { } t2;
struct T3 : A, n::N { } t3, *p3;
enum E : int { x } e;
enum class F : int { x } f = F::x;
int main() { struct T4 : A, B { } t4; enum G : char { y } g = y; return g; }
struct M { struct T5 : A, B { } t5; enum : int { z } h; int k : 3; private: using U = int; int operator<<(int); public: static A *(*q)(int); protected: friend struct Q; };
struct W : A { public: using A::operator=; private: static int f(int a = (3)); int g [[gnu::packed]], h; public: enum { w1 } w __attribute__((packed)), w2; };
struct V { public:
#pragma one
  int a;
private:
#define X 3
  int b = X; protected:
#if 1
  int c;
#endif
};
