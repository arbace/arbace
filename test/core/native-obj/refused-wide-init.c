/* Our own writing (c-random-1230). A static object's 128 bits that begin as a constant: the images' evaluator has numbers of 64. */
/* nobj-refused: no constant this evaluator has */
struct tally { unsigned __int128 all; };
long tide(long a) { static struct tally seen[1] = { { 0 } }; seen[0].all += a; return (long) (seen[0].all >> 3); }
