template <class T> int g() { using T = int; return sizeof(T); } int main() { return g<char>() - 4; }
