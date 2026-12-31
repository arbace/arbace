/* Our own writing (dup-key-1231): a box may hold a smaller one, and how many eggs lie in it is asked of the box inside first: the function calls itself, and a compile-time assertion
 * hangs on what that call gave. The unit asks an object's size too, and with that every assertion is looked into: whether the function called asks __builtin_constant_p, beside the
 * one it is called from. Here they are the same one, and a set of the two names was written out, which takes none twice: "Duplicate key: eggs_in", and no object.
 * nobj-no-undef: too_many
 * nobj-mutant: sizes-one
 */
struct box { const struct box *inner; int eggs; char label[10]; };
extern void too_many (void) __attribute__ ((error ("more eggs than a box holds")));
int eggs_in (const struct box *b) {
  int below = b->inner ? eggs_in (b->inner) : 0;
  if (below > 500 && __builtin_constant_p (below)) too_many ();
  return below + b->eggs;
}
unsigned long room (struct box *b, int from) { return __builtin_object_size (b->label, 1) + from; }
