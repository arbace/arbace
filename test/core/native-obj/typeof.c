/* Our own writing (khost-1226): a parameter's type asked of an expression, which is evaluated only where its type is variably modified.
 * nobj-mutant: param-typeof
 */
/* a cake by a recipe: how the flour, the eggs and the minutes are given is asked of a spoon out of the row, of a number at address 0 (read, it is a fault) and of a
   call that counts how often it is asked */
static const short spoons[] = { 3, 40, 5 };
int asked;
static long ask(void) { return ++asked * 8; }
long stir(__typeof__(spoons[ask() & 1]) flour, __typeof__(*(int *) 0) eggs, __typeof__(ask()) minutes) { return flour * 100 + eggs * 10 + minutes; }
long bake(int *eggs) { return stir(spoons[1], *eggs, sizeof(spoons[0]) + ask()); }
/* a jar's sugar comes in a number as narrow as the jar's own, asked of a jar at address 0; what is over 255 grams is spilt */
struct jar { int label; unsigned char grams; };
int sweeten(int cups, __typeof__(((struct jar *) 0)->grams) sugar) { return cups * 1000 + sugar; }
int spill(const struct jar *j, int more) { return sweeten(j->label, j->grams + more); }
