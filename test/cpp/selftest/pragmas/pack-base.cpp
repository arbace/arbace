struct B { int i; };
#pragma pack(1)
struct D : B { char c; };
int main() { D d; d.i = 1; return d.i; }
