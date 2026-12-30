/* Our own writing (knative-1226): a till's receipt, its lines written in two units into one section and read by a loop from the section's start to its stop, each line's length in its first word.
 * The linker lays the units' lines end to end; an object aligned over a word's 8 for its size, as x86-64's compiler aligns it, leaves a hole there, and the reader takes it for a line.
 * nobj-mutant: table-room
 */
struct item { long bytes; const char *what; long pence; };
struct offer { long bytes; const char *what; long pence, off; };
struct note { long bytes; char words[56]; };
#define LINE static __attribute__((section("receipt"), used))
LINE struct offer tea = { sizeof(struct offer), "tea", 340, 40 };
LINE struct item milk = { sizeof(struct item), "milk", 115 };
LINE struct offer jam = { sizeof(struct offer), "jam", 280, 30 };
LINE struct note thanks = { sizeof(struct note), "thank you" };
LINE struct item bag = { sizeof(struct item), "bag", 10 };
long till(void) { return tea.pence - tea.off + milk.pence + jam.pence - jam.off + bag.pence; }
/* an object of its own alignment keeps it, whatever its size */
static __attribute__((aligned(64))) char drawer[70];
int fits(void) { return (int)((unsigned long)drawer & 63); }
const char *who(void) { return __func__; }
