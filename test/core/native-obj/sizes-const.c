/* Our own writing (one-size-0102): a size kept in a local of its own is a constant to __builtin_constant_p where the analysis knows it as a number, the unknown among them, as gcc 15.2 -O2 has it: a call
 * that is an error stands behind it, and was refused. One that only the running program knows is none: refused-sizes-const.c. `carried` has it beside a call's value, `chosen` asks for its least with another.
 * nobj-opts: -O2
 */
typedef unsigned long ul;
struct crate { int kind; char label[16]; int load; };
struct truck { long plate; struct crate *first; };
extern void wrong(void) __attribute__((error("no constant")));
extern void see(ul); extern ul upto(const char *, ul);
void kept(struct crate *c) { const ul n = __builtin_object_size(c->label, 1); if (!__builtin_constant_p(n) || n == 0 || n == (ul)-1) wrong(); see(n); }
void carried(struct truck *t) { const ul n = __builtin_object_size(t->first->label, 1), k = upto(t->first->label, n); if (!__builtin_constant_p(n) || n != 16) wrong(); see(k); }
void chosen(struct crate *c) { char own[9]; const ul d = sizeof(own), n = __builtin_object_size(c->label, 1), m = d - 1 < n ? d - 1 : n; if (!__builtin_constant_p(m) || m != 8) wrong(); own[0] = c->label[0]; see(m + (ul)own[0]); }
void unknown(char *p) { const ul n = __builtin_object_size(p, 0); if (!__builtin_constant_p(n) || n != (ul)-1) wrong(); see(n); }
