struct S { S(); ~S(); }; int main(int c, char **) { switch (c) { case 0: S s; break; case 1: return 1; } return 0; }
// error: jump to case label bypasses the initialization of 's'
