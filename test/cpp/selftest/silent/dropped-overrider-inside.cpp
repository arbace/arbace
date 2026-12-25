// cpp-lookup-late-2-1225 (B3): the overrider of a member's base
#include "dropped-overrider-inside.hpp"
int main(){H h;B&b=h.e[1];printf("%d\n",b.f(1));}
