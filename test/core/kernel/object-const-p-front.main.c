/* Beside object-const-p-front.c. */
int printf (const char *, ...);
extern int by_comma[5], not_taken[3], compared[5], sizes[7];
int rung (int);
int ringers = 6;
static void line (const char *name, const int *v, int n) { printf ("%s", name); for (int i = 0; i < n; i++) printf (" %d", v[i]); printf ("\n"); }
int main (void)
{
	line ("comma", by_comma, 5); line ("not taken", not_taken, 3); line ("compared", compared, 5); line ("sizes", sizes, 7);
	printf ("%d %d\n", rung (0), rung (1));
	return 0;
}
