// cpp-lookup-late-2-1225 (B3): the global T had been taken, 1 for 4
#include "dropped-hiding-name.hpp"
namespace n{int g(){return sizeof(T);}}int main(){printf("%d\n",n::g());}
