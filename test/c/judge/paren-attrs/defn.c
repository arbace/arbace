int seen;
void (__attribute__((ms_abi)) direct)(int a) { seen = a; }
int main(void) { direct(7); return seen != 7; }
