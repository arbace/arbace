/* Our own writing: a program that a loader puts together with library.c's: names of the program's in the library's place, an object of the library's copied into the program, its functions'
 * addresses, a thread-local of the library's, constructors of both. The C library's part (printf, the start, the threads' blocks) is the loader's own. */
extern int printf(const char *, ...);
int common = 500; int asked(void) { return 11; } int of_program(int k) { return 1000 * k; }
extern int mine, both(void), (*which(int))(void), *place(int), *thread_place(void); extern const char *const words[2]; extern long step(int);
extern __thread int each; static __thread int own = 5;
static long (*const steps[])(int) = { step }; static int *const at = &mine;
__attribute__((constructor)) static void begin(void) { printf("the program begins: %d\n", mine); }
int main(int argc, char **argv) {
  printf("%d %d %d %d\n", both(), which(0)(), which(1)(), which(0) == asked);
  for (int i = 1; i < 4; i++) printf("%ld ", steps[0](i) + (own += i));
  printf("\n%d %d %d %d %d\n", common, mine, *place(2), each, own);
  printf("%d %d %d %d %d\n", place(0) == &common, place(1) == &mine, at == &mine, thread_place() == &each, steps[0] == step);
  printf("%s, %s; %d\n", words[0], words[1], argc);
  return 3;
}
