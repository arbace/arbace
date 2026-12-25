// cpp-lookup-late-2-1225 (B3): the base's v had been taken and the class laid out without the union
#include "dropped-union.hpp"
int main(){C c;printf("%d %d\n",c.v,(int)sizeof(C));}
