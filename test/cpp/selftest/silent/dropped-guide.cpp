// cpp-lookup-late-2-1225 (B3): another guide had been taken
#include "dropped-guide.hpp"
int main(){printf("%d\n",(int)sizeof(S(1))+S(1).k*(int)sizeof(decltype(S(1).k)));S s(1);printf("%d\n",__is_same(decltype(s),S<char>));}
