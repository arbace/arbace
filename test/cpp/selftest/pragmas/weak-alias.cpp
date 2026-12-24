extern "C" int real1(void) { return 7; }
_Pragma("weak alias1 = real1")
extern "C" int alias1(void);
int main() { return alias1(); }
