/* The guard word (-fstack-protector-strong; __stack_chk_fail, __stack_chk_guard) read where a kernel keeps it: one for each processor, by a segment and a name, or one for each task,
   by a system register and a distance. With an array that is a parameter's copy, one in a structure, and memory taken while the function runs. Our own writing: a postman's bag. */
/* nobj-opts: -fstack-protector-strong -mstack-protector-guard=tls -mstack-protector-guard-reg=gs -mstack-protector-guard-symbol=desk_word -fzero-call-used-regs=used-gpr */
/* nobj-opts-arm64: -fstack-protector-strong -mstack-protector-guard=sysreg -mstack-protector-guard-reg=tpidr_el0 -mstack-protector-guard-offset=16 -fzero-call-used-regs=used-gpr */
/* nobj-with: --regs body --peep all */
/* nobj-mutant: guard-unread */
/* (the word's name: desk_word) */
extern long weigh(const void *bag, long n); extern void turn(void);
struct bag { long street; char letters[24]; };
long round_of(struct bag *b, long n) { struct bag mine = *b; for (long i = 0; i < n; i++) mine.letters[i] ^= i + 1; return weigh(&mine, sizeof mine) + mine.street; }
long folded(long n) { char *more = __builtin_alloca(n); for (long i = 0; i < n; i++) more[i] = i * 3; return weigh(more, n); }
/* the word of the place where it began, whoever changes it on the way back again */
long walk(long a) { long doors[4] = { a, a + 1, a * 2, 7 }; turn(); turn(); return weigh(doors, sizeof doors); }
/* nobj-no-steps: its program sets a handler of SIGABRT, for which musl blocks every signal, a step's too */
