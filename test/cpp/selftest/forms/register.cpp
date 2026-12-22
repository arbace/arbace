// std: gnu++14
int f(register int a) { return a; }
int main() {
    register int r = 0;
    return f(r);
}
