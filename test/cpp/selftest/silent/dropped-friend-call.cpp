// cpp-lookup-late-2-1225 (B3): a worse function had been called, 2 for 3
#include "dropped-friend-call.hpp"
int main(){Z z{1};printf("%d\n",f(z));}
