/* lost has no definition; it stands in a table of functions nobody calls through. The table is there all the same: the program is refused. */
int lost(int);
static int one(int n) { return n + 1; }
int (*const table[2])(int) = { one, lost };
int main(void) { return table[0](2) == 3 ? 0 : 1; }
