/* Our own writing. nobj-refused: floating or vector member */
struct pair { long a; double b; };
long sum(struct pair p) { return p.a; }
