// a generic lambda beside another, both converted to void (*)(int): the first by its conversion function template (g++.dg's cpp1z/noexcept-type27.C)
int main() { bool y = true; y ? [](auto) noexcept {} : [](int) {}; return 0; }
