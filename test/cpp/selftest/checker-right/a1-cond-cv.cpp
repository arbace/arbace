int main() { int t = 1, k = 0; volatile int vk = 0; (t ? k : vk) = 0; return k; }
