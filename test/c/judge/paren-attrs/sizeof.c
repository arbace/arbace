int main(void) { return sizeof(int (__attribute__((ms_abi)) *)(int, int)) != sizeof(void *); }
