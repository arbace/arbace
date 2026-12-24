// a single case inside a case range (a9a3's N1): g++ 15.2's words, "duplicate case value" (clang++ 23's
// with '3', the queue's f.txt); before, through gen to ci's check of the lowered C
int sw(int x) { switch (x) { case 1 ... 5: return 1; case 3: return 2; default: return 0; } }
int main() { return sw(3); }
