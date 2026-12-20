// std: gnu++20
// queue 872: several declarators, using enum, requires-clauses on a member and its definition
// text: {:ConceptDecl 1, :template 1, :requires 1}
const unsigned One = 1, Ten = 10;
constexpr int Two = 2, Three { 3 };
enum class Pig { OINK = 4 };
struct W { using enum Pig; };
namespace [[deprecated]] old { int q = 5; }
template <class T> concept C = sizeof (T) == 4;
template <class T> struct Q { int m () requires C<T>; int m (); };
template <class T> int Q<T>::m () requires C<T> { return 6; }
template <class T> int Q<T>::m () { return 7; }
int main () { return (Ten != 10) + 2 * (Three != 3) + 4 * ((int) W::OINK != 4) + 8 * (old::q != 5) + 16 * (Q<int> ().m () != 6) + 32 * (Q<char> ().m () != 7); }
