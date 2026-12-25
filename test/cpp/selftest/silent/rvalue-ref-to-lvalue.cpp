// cpp-native-ordinary-1225: a variable's rvalue reference binds no lvalue of its type, [dcl.init.ref]/5.4.4: `const auto &&r = i;` had been taken
int main() { int i = 1; const auto &&r = i; return r; }
