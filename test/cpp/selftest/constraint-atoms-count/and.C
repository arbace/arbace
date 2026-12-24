// atoms: 1 -- a conjunction false by its first atom: the second never evaluated ([temp.constr.op]/3)
template <class T> requires (sizeof(T) == 1) && (T::v > 0) char f(T);
long f(...);
static_assert(sizeof(f(1)) == 8);
