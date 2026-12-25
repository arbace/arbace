// cpp-lookup-late-2-1225 (B3): the global operator new and delete had been called
#include "dropped-new.hpp"
int main(){C*c=new C;delete c;printf("\n");}
