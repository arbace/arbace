struct NC { NC(); NC(const NC &) = delete; }; struct H { NC n; }; H h; template <class T> auto bd(T &t) { T u(t); return 1; }
template <class T> concept C = requires(T &t) { bd(t); };
int main() { return C<H>; }
// error: call to deleted function
