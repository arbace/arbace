// std: gnu++20
// queue 872 (item 230): a module declaration under an #if and with its ; from a macro; no program
// text: {:unplaced 2}
#define SEMI ;
#if 1
export module bob;
#endif
export int x;
#define PRIVATE_SEMI private ;
module :PRIVATE_SEMI
int i SEMI
