// atoms: 2 -- the counter's control: a conjunction true by its first atom evaluates its second
template <class T> requires (sizeof(T) == 4) && (sizeof(T) > 2) char f(T);
long f(...);
static_assert(sizeof(f(1)) == 1);
