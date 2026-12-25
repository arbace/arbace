// cpp-macro-heads-1225: a member's name against a header's parameter of the same name, [temp.local]/7 (the queue's cpp-param-shadow-1224)
#include <stdio.h>
template <class T> struct A { typedef int U; void f(); };
template <class U> void A<U>::f() { U u = 300; printf("%d\n", (int)u); }
int main() { A<char>().f(); }
