// two case ranges of one switch sharing values (a9a3's N1): g++ 15.2's words, "duplicate (or overlapping) case value"
// (clang++ 23's "duplicate case value '5'", the queue's f.txt); before, through gen to ci's check of the lowered C
int sw(int x) { switch (x) { case 1 ... 5: return 1; case 4 ... 9: return 2; default: return 0; } }
int main() { return sw(4); }
