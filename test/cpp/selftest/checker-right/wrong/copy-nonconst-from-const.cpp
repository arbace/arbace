struct X { int v; X(); X(X &); }; struct Y { X x; };
int f(const Y &p) { Y r = p; return r.x.v; }
int main() { }
// error: 2:
