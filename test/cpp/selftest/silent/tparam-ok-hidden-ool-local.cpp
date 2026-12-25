// cpp-macro-heads-1225: a member's name against a header's parameter of the same name, [temp.local]/7 (the queue's cpp-param-shadow-1224)
#include <stdio.h>
template <class T> struct B { void f(); typedef char U; };
template <class U> void B<U>::f() { int U = 5; printf("%d\n", U); }
int main() { B<long>().f(); }
