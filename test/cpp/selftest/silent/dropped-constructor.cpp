// cpp-lookup-late-2-1225 (B3): the implicit default constructor had run, 1 for 2
#include "dropped-constructor.hpp"
int main(){C c;printf("%d\n",c.x);}
