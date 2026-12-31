/* Our own writing: a program that runs wherever it is put: objects that hold the addresses of others, of text and of functions, corrected by moves.s before it runs. */
extern long put(const char *s, long n);
static int calls;
static void say(const char *s) { long n = 0; while (s[n]) n++; put(s, n); calls++; }
static void first(void) { say("first\n"); }
void second(void) { say("second\n"); }
static const char *const words[] = { "an address in constants\n", "another\n" };
struct link { struct link *next; const char *word; void (*call)(void); };
extern struct link a, b;
struct link a = { &b, "a\n", first }, b = { &a, "b\n", second };
int numbers[4] = { 1, 2, 3, 4 }, *third = &numbers[2];
static long big;
int run(long *stack) {
  struct link *l = &a;
  say(words[0]); say(words[1]);
  for (int i = 0; i < 3; i++) { say(l->word); l->call(); l = l->next; }
  *third += 4; big = numbers[2];
  if ((unsigned long) &numbers < 0x10000000) say("it stands where it was linked\n");
  return calls * 10 + (int) big;
}
