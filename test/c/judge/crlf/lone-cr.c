static const char a[] = R"(ab)", b[] = R"(a
b)";
int main (void) { return sizeof a != 4 || a[1] != 13 || sizeof b != 5 || b[1] != 13 || b[2] != 10; }
