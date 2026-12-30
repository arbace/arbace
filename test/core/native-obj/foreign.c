/* Our own writing (khost-1226): types of another calling convention, as a header of a firmware's services has them: a table's members, a typedef, a parameter.
 * Nothing calls through one and nothing is defined by one, so the code has nothing of it: such a pointer is a number like another.
 */
#define FW __attribute__((ms_abi))
typedef unsigned long (FW *service)(int, void *);
struct services { long head; unsigned long (FW *get)(long *when, void *); service set; void (FW *reset)(int, unsigned long, ...); int (*own)(int); };
extern FW int elsewhere(int);
void fill(struct services *s, service by, int (*own)(int)) { s->head = sizeof *s; s->get = 0; s->set = by; s->reset = (void (FW *)(int, unsigned long, ...))by; s->own = own; }
int has(const struct services *s) { return (s->get != 0) * 100 + (s->set != 0) * 10 + ((void *)s->reset == (void *)s->set); }
int calls(const struct services *s, int k) { return s->own(k) + 1; }
