// review 495's F2: a macro whose body parenthesises a value (`#define P (2)`), the whole of an expression node: CP73 (c) wraps the
// value, which cannot carry metadata, as (cpp/macro "P" value), its parentheses in the wrap's :c/aparen; the reader once put the
// paren mark itself in the form, an object the .ae text could not write as data
#define P (2)
int g(int);
int c = (P);
int d = P + 1;
int e = g(P);
int f = -P;
int h = (P) + (P);
#define Z ((0))
int k[Z + 1];
