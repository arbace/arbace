struct Z { }; struct K { int d; }; struct L : Z, K { }; int K::*kp = &L::d;
int main() { }
