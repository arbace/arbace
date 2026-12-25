// cpp-owed-3-1225: an address of a variable of internal linkage that is defined later
extern "C" int printf(const char *, ...);
namespace { extern int hid; int hf(); } extern const int *const p; extern int &r; int early() { printf("%d %d\n", p ? *p : -1, &r ? r : -1); return 1; } int e = early(); const int *const p = &hid; int &r = hid; namespace { int hid = 7; int hf() { return 1; } } int main() { }
