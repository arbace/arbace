#pragma pack(4)
struct V { char c; virtual int f() { return 1; } };
int main() { V v; return v.f(); }
