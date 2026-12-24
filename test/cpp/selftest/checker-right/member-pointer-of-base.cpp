struct K { int d; }; struct L : K { }; int K::*kp = &L::d;
int main() { }
