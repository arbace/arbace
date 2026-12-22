int main(void) { typeof(true) v = true; return (_Generic(true, bool: 1, int: 2) == 1 ? 0 : 1) + (_Generic(nullptr, void *: 1, default: 2) == 2 ? 0 : 2) + (sizeof(v) == 1 ? 0 : 4); }
