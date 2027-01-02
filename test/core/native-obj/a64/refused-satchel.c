/* Our own writing: a structure of 8 bytes as an asm statement's operand, whole in a register: x86-64 takes one (satchel), arm64 not yet.
 * nobj-refused: a structure or union: of the native back end's
 */
struct entry { unsigned long bits; };
unsigned long flipped(const struct entry *e) { unsigned long r; asm("mvn %0, %1" : "=r"(r) : "r"(*e)); return r; }
