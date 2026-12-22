// std: gnu++20
// after-tag 238: g++'s reading (using-enum-10.C): `Hog (Hog::OINK);` makes a temporary, (cpp/construct Hog Hog/OINK); clang refuses it
// per [stmt.ambig], whose disambiguation is syntactic: a declaration, of a qualified declarator-id in a block, ill-formed;
// it had read as a declaration of Hog::OINK, printed `Hog Hog::OINK;`, which does not compile (since 872, kept as its text)
struct Hog { enum class K : int { OINK }; using enum K; K k; Hog (K a) : k (a) { } };
int made = 0;
struct S { static int k; S (int a) { made += a; } };
int S::k = 2;
int g = 3;
int h () { Hog (Hog::OINK); S (S::k); S (::g); return made; }
int main () { return h () - 5; }
