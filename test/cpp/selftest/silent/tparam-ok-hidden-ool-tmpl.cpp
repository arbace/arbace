// cpp-macro-heads-1225: a member's name against a header's parameter of the same name, [temp.local]/7 (the queue's cpp-param-shadow-1224); g++ 15.2 refuses it
#include <stdio.h>
template <class T> struct A { struct B { char c[3]; }; typedef char C; template <class U> void g(U); };
template <class B> template <class C> void A<B>::g(C) { printf("%d %d\n", (int)sizeof(B), (int)sizeof(C)); }
int main() { A<double>().g(1L); }
