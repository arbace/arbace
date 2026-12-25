template <class T> struct tg { typedef typename tg::nope type; };
int main() { }
// error: 'nope' in 'tg' does not name a type
