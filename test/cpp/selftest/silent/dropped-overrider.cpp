// cpp-lookup-late-2-1225 (B3): the base's f had run, 1 for 2
#include "dropped-overrider.hpp"
int main(){D d;B&b=d;printf("%d\n",b.f(1));}
