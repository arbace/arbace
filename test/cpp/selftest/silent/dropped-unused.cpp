// cpp-lookup-late-2-1225 (B3): nothing of what was dropped is used: no refusal
#include "dropped-unused.hpp"
int main(){T t=65;Bv b;Cv v;C c;printf("%c %d %d %d %d %d %d %d\n",t,b.f(1),Ov::s(),v.v,S2<int>::v,(int)(::c|::d),f(2),c.k());}
