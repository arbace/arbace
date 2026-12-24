// cpp-checker-cond-1224 (a32a's z05): c && true and c || false contextually convert c to bool, operator bool the best beside
// operator int * ([over.match.best.general]/2.2)
int g; struct C { operator bool() { return true; } operator int *() { return &g; } };
int main() { C c; return (c && true) + (c || false); }
