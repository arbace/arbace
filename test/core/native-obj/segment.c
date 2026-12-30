/* Our own writing (knative-1226): objects in a segment, one instruction an access; the stack pointer's variable.
 * nobj-mutant: seg-plain
 */
typedef unsigned long ul; typedef unsigned char u8; typedef __seg_gs struct cpu cpu_t;
struct cpu { ul pad; int count; short small; u8 flag; signed char sign; unsigned wide; ul stamp; _Bool on; int list[4]; struct { u8 a, b; } in; };
#define here ((cpu_t *) 0)
int count(int by) { here->count += by; return here->count; }
long mix(void) { return here->small * 3l + here->flag * 5 + here->sign * 7 + here->wide; }
void set(short a, u8 b, signed char c, unsigned d, _Bool e) { here->small = a; here->flag = b; here->sign = c; here->wide = d; here->on = e; }
ul stamp(ul x) { ul old = here->stamp; here->stamp = x; return old; }
int pick(int i) { return here->list[i]++ + here->in.b; }
int at(cpu_t *p, int i) { return p[i].list[1] + p[i].in.a + (p->on ? 1000 : 0); }
register ul stack_now __asm__("rsp");
int near(void *local) { long d = (char *) local - (char *) stack_now; return d > -65536 && d < 65536; }
