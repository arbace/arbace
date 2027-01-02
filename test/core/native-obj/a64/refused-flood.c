/* Our own writing: copies too asked in place of calls. */
/* nobj-opts-arm64: -finline-stringops */
/* nobj-refused: -finline-stringops */
/* nobj-mutant: any-option */
void carry(char *to, const char *from, unsigned long n) { __builtin_memcpy(to, from, n); }
