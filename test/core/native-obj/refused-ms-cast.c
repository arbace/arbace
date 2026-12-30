/* Our own writing (khost-1226): a call through a cast alone, behind a typedef.
 * nobj-refused: a call by the calling convention ms_abi
 */
typedef int __attribute__((ms_abi)) service(int);
int ask(void *p, int k) { return ((service *)p)(k); }
