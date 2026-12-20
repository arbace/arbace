// std: gnu++20
// queue 872: an attribute between an unnamed union's static and its key
// text: {:member 1}
static __attribute__((unused)) union { int a; float b; };
int main() { return a; }
