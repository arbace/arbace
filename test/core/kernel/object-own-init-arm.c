/* selfinit-1227 (doc/core/SPEC.md §15.90): a compound literal that reads the object it initializes, in a conditional's arm or after a comma. gcc stores
   it in place as if it stood alone; the value c2r prints is whole before it is stored: refused by name. Judged by core-kernel c2r-objects-judge.
   Arbace's own, EPL-1.0. */
/* c2r-refused: an initializer that reads its own object in a conditional's or a comma's compound literal */
struct pallet { int base, mid, top; };
int either(int n) { struct pallet p = n > 3 ? (struct pallet){ .base = n, .mid = p.base + 1 } : (struct pallet){ .base = 1 }; return p.base * 100 + p.mid; }
