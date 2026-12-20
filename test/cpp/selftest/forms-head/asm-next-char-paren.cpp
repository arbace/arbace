// std: gnu++20
// queue 872: a character literal ( before a declaration with an asm label
extern "C" int one() { return 1; }
int h(char c = '(') { return 0; }
int k(char c = '(');
extern "C" int l() asm("one");
int main() { return k(); }
int k(char) { return 0; }
