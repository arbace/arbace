struct S;
int x;
int a = _Generic (x, struct S: 1, default: 2);
int b = __extension__ _Generic (x, struct S: 1, default: 2);
