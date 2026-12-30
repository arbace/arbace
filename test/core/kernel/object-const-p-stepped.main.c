/* Beside object-const-p-stepped.c. */
int printf (const char *, ...);
extern char stands[], moved[], numbers[];
const char *in_a_block (void);
long from_the_gate (int);
int main (void)
{
	printf ("stands %s\nmoved %s\nnumbers %s\nin a block %s\n", stands, moved, numbers, in_a_block ());
	printf ("%ld %ld\n", from_the_gate (0), from_the_gate (3));
	return 0;
}
