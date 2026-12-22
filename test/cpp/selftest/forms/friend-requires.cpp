// std: gnu++20
// after-tag 245: a constrained friend template of a class is kept as its text, `friend` once: before 872's accounting rule it printed as
// `friend template <typename T> requires C<T> friend int m(T, S);;`, and the trailing requires-clause of `n` was lost
// text: {:ConceptDecl 1, :unaccounted 1, :requires 1, :template 2}
template <class T> concept C = sizeof(T) > 1;
class S
{
    int k = 2;
    template <class T> requires C<T> friend int m(T, S);
    template <class T> friend int n(T, S) requires C<T>;
    template <C T> friend int p(T, S);
};
template <class T> requires C<T> int m(T, S s) { return s.k - 1; }
template <class T> int n(T, S s) requires C<T> { return s.k; }
template <C T> int p(T, S s) { return s.k + 1; }
int main() { return m(1, S()) + n(1, S()) + p(1, S()) - 6; }
