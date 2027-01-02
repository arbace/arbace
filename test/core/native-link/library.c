/* Our own writing: a shared library of one file, which uses.c's program loads. */
#define OWN __attribute__((visibility("hidden")))
extern int printf(const char *, ...);
int common = 1, mine = 2; OWN int shut = 3; const char *const words[] = { "a word", "another" };
extern int of_program(int);
__thread int each = 7; static __thread long apart[4] = { 1, 2, 3, 4 };
int asked(void) { return 10; }
OWN int asked_inside(void) { return 20; }
int both(void) { return asked() + asked_inside(); }
int (*which(int k))(void) { return k ? asked_inside : asked; }
int *place(int k) { return k == 0 ? &common : k == 1 ? &mine : &shut; }
long step(int by) { each += by; apart[by & 3] += each; common++; mine++; shut++; return of_program(by) + apart[by & 3] + each; }
int *thread_place(void) { return &each; }
__attribute__((constructor)) static void begin(void) { mine += 40; printf("the library begins\n"); }
__attribute__((destructor)) static void end(void) { printf("the library ends: %d %d %d %d\n", common, mine, shut, each); }
