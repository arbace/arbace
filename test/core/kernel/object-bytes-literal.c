/* The bytes of a compound literal (doc/core/SPEC.md §15.56): an object like any local, which gcc knows through a pointer that was given it; a literal written in the question itself is a store, an
   effect to the size builtins, and has none. c2r knew none of them, so a check of a length known only when the program runs was not made.
   Judged with object-bytes-literal.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-literal */
#define PART(p) ((long)__builtin_object_size(p, 1))
#define REST(p) ((long)__builtin_object_size(p, 0))
struct stop { int at; char name[10]; int wait; };
struct line { int number; struct stop stops[3]; };
void met(void *);

void all(long *a, int k)
{
	char *word = (char[3]){ 0 };
	struct stop *one = &(struct stop){ .at = k }, *two = (struct stop[2]){ { 1 }, { 2 } }, *inner = &((struct line){ k }).stops[1];
	int *number = &(int){ k };
	met(word); met(one); met(two); met(inner); met(number);
	a[0] = PART(word); a[1] = PART(word + 1); a[2] = PART(one->name); a[3] = REST(one->name); a[4] = PART(two); a[5] = PART(two[1].name); a[6] = REST(two[1].name);
	a[7] = PART(inner->name); a[8] = REST(inner); a[9] = PART(number); a[10] = PART((char[3]){ 0 }); a[11] = PART((&(struct stop){ 0 })->name); a[12] = PART(((struct line){ 0 }).stops[1].name);
}
/* N letters into five, -1 for more than there is room for */
int spell(int n)
{
	char *word = (char[5]){ 0 };
	long room = REST(word);
	if (room != -1 && room < n) return -1;
	__builtin_memset(word, 'e', n);
	met(word);
	return word[n - 1];
}
