// cpp-lookup-late-2-1225 (B3): the primaries had been taken, 1 1 1 for 2 3 2
#include "dropped-specialization.hpp"
int main(){printf("%d %d %d\n",S<int>::v,S<Ar<char,12>>::v,vt<int>);}
