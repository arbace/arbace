// cpp-lookup-late-2-1225 (B3): a requirement had been answered without the member, 2 for 1
#include "dropped-requirement.hpp"
template<class T>int f(T t){if constexpr(requires{t.zz(1);})return 1;else return 2;}int main(){printf("%d\n",f(Q()));}
