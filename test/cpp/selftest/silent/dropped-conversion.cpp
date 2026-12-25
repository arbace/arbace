// cpp-lookup-late-2-1225 (B3): the other conversion function had been taken, 1 for 2
#include "dropped-conversion.hpp"
int main(){C c;int i=c;printf("%d\n",i);}
