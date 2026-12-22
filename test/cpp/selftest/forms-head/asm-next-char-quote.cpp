// std: gnu++20
// queue 872: a character literal " before a declaration with an asm label
int h(char c = '"');
int s(const char *p = "a");
extern "C" int l() asm("other");
int main() { return h(); }
int h(char) { return 0; }
