// cpp-dep-bases-1225 (a99929's reading): a member class specialized after its class's layout needed it, `C c;` in Q: refused, both compilers' error
extern "C" int printf(const char *, ...);
template <class T> struct Q { struct C { T t[4]; }; C c; int n; }; template <> struct Q<int>::C { char a; }; int main() { printf("%d\n", (int)sizeof(Q<int>)); }
