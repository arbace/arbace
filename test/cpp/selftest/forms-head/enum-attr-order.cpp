// std: gnu++20
// enum-header-1222 (its review's I1): an enumeration's attributes after its key, GNU's before the standard one: the form, whose print
// writes the standard one first (the accounting rule compares them in place, GNU's apart)
enum __attribute__((packed)) [[gnu::aligned(4)]] G { g = 1 };
enum [[gnu::aligned(4)]] __attribute__((packed)) H { h = 2 };
int main () { return g + h != 3; }
