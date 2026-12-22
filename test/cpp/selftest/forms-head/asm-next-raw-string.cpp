// std: gnu++20
// queue 872: a raw string before a declaration with an asm label
int h(const char *p = R"x(a " ( b)x");
extern "C" int l() asm("other");
int v(int a = 1'0'0, char c = ')');
int w asm("ww") = 0;
int main() { return h() + v() + w; }
int h(const char *) { return 0; }
int v(int, char) { return 0; }
