// cpp-inline-vars-1224: an own header's variables, none named here, had never run; g++'s output
extern "C" int printf(const char *, ...);
#include "header-vars.hpp"
int main() { printf("main\n"); }
