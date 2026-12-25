template <class T> struct V { static int s; }; template <class A = int> int V<A>::s = 1;
int main() { return V<int>::s; }
