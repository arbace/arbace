// an instantiation-dependent noexcept-specifier whose operand is an expression other than a template parameter, in a function
// type of a signature: the Itanium C++ ABI's `DO <expression> E`. The code generator writes DO only for a template parameter's
// operand (noexcept-type-dependent) and refuses this one by name, never `Do`: refused
template <class T> int q(void (*)() noexcept(noexcept(T()))) { return 1; }
void fx() noexcept {}
int main() { return q<int>(fx) - 1; }
