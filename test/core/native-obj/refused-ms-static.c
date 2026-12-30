/* Our own writing (khost-1226): a static function by a convention of its own, given away: no attribute of a global name says so.
 * nobj-refused: the attribute ms_abi
 */
static __attribute__((ms_abi, noinline)) int serve(int k) { return k + 1; }
void *given(void) { return (void *)serve; }
