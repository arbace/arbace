// std: gnu++20
// queue 872: comments in a declared name's qualifier
int x2() { return 0; }
namespace n { int x2(); struct S { friend int // one of n
 ::x2(); friend int /* n */ ::x2(); friend int ::/* c */x2(); }; }
namespace m { int y(); struct T { int f(); static int s; }; }
int m:: /* c */ y() { return 0; }
int m /* a */ :: /* b */ T /* c */ :: /* d */ f() { return 0; }
int m::T
// :: e
::s = 0;
int main() { return x2() + m::y() + m::T().f() + m::T::s; }
