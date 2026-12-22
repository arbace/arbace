_Pragma ("message (\"a \\\\ b\")") _Pragma("pack(2)")
struct P { char c; int i; };
#pragma pack ()
int main (void) { return sizeof (struct P) != 6; }
