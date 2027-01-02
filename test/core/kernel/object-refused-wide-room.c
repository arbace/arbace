/* Room lent as a type that Rust has none for: a surveyor's case, a row of characters, read as a _BitInt(128), a _Float16 and a _BitInt(20). c2r refuses each by name and the function stays in C, its room as gcc lays it; the sizes that c2r asks for on the way are known (doc/core/SPEC.md §15.20), and a function beside them that reads its room as a double is printed. Arbace's own. */
/* c2r-refused: chains: type bitint */
/* c2r-refused: rods: type: type :float16 */
/* c2r-refused: links: type bitint */
/* c2r-printed: paces */
extern void fill(void *);
long chains(void) { char room[32]; fill(room); return (long)(*(_BitInt(128) *)room >> 3); }
double rods(void) { char room[6]; fill(room); return ((_Float16 *)room)[1]; }
int links(void) { char room[8]; fill(room); return ((_BitInt(20) *)room)[1]; }
double paces(void) { char room[16]; fill(room); return ((double *)room)[1]; }
