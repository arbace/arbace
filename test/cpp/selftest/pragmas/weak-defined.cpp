#pragma weak hook
extern "C" { int hook(void) { return 1; } }
int main() { return hook(); }
