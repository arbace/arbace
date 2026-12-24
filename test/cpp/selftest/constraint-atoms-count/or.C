// atoms: 1 -- a disjunction true by its first atom: the second never evaluated ([temp.constr.op]/4)
template <class T> requires (sizeof(T) == 4) || (T::v > 0) char f(T);
long f(...);
static_assert(sizeof(f(1)) == 1);
