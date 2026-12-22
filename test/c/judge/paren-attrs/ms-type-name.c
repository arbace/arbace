/* queue 873: ms_abi after a type name's specifiers is its function type's */
int main(void) { return (int __attribute__((ms_abi)) (*)(int, int))0 != 0; }
