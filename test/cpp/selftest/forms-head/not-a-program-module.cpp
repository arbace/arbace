// std: gnu++20
// queue 872 (item 230): a module declaration under an #if and with its ; from a macro; no program;
// a template header before `export`
// text: {:unplaced 2, :module 1}
#define SEMI ;
#if 1
export module bob;
#endif
export int x;
#define PRIVATE_SEMI private ;
module :PRIVATE_SEMI
int i SEMI
template <class T> struct X { };
template <> export struct X<int>;
