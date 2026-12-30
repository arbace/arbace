/* Beside object-shim-handed.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *calloc(size, size);
void *cask(size pints) { return calloc(pints + 1, 1); }
void spilt(size n, size any) { printf("spilt %lu %lu\n", n, any); }
int evening(int), morning(int), noon(int), count(void);
int main(void) { printf("%d %d", evening(1), morning(2)); printf(" %d", noon(3)); printf(" %d\n", count()); return 0; }
