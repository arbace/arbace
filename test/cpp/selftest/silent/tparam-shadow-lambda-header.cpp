template <class T> int g() { auto l = []<class T>(T t) { return (int)t; }; return l(0); } int main() { return g<long>(); }
