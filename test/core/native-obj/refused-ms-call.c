/* Our own writing (khost-1226): a call of a member of a table.
 * nobj-refused: a call by the calling convention ms_abi
 */
struct services { int (__attribute__((ms_abi)) *get)(int); };
int ask(const struct services *s, int k) { return s->get(k); }
