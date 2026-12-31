/* Our own writing: an atomic object of 16 bytes, which no one instruction reads or writes.
 * nobj-with: --hosted
 * nobj-refused: an atomic object no one instruction reads or writes
 */
_Atomic __int128 far; __int128 seen(void) { return far; }
