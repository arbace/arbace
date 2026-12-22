int seen;
void (__attribute__((ms_abi)) *r)(int);
__attribute__((ms_abi)) void set(int a) { seen = a; }
int main(void) { r = set; r(7); return seen != 7; }
