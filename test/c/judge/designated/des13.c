struct shelf { char row; long load; short books[]; };
struct shelf top = {.load = 652, {}}, low = {'c', .load = 7, {}};
int main(void) { return (top.row != 0) + (top.load != 652) * 2 + (top.books != (short *) (&top + 1)) * 4 + (low.row != 'c') * 8 + (low.load != 7) * 16 + ((char *) low.books - (char *) &low != sizeof low) * 32; }
