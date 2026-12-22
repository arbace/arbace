int seen;
void (__attribute__((ms_abi)) *r)(int);
void (__attribute__((ms_abi)) direct)(int a) { seen = a; }
typedef int (__attribute__((ms_abi)) *cb_t)(int, int);
struct S { void (__attribute__((ms_abi)) *cb)(int); };
void (*kept)(int) __attribute__((ms_abi));
int (__attribute__((noreturn)) *nr)(void);
int main(void) { r = direct; r(7); return seen != 7; }
