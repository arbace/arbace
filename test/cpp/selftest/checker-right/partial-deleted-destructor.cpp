// A partial specialization's argument using a class whose destructor is implicitly deleted (a base's is private): a substitution failure when
// it is matched ([temp.deduct.general]/8), the primary chosen, no error at the class ([class.dtor]/7 deletes the destructor, nothing uses it)
template <class...> using V = void; template <class T> T &&dv();
template <class T> struct HB { private: HB(HB &&); ~HB(); }; template <class T> struct H : HB<T> {}; template <> struct H<long> { int operator()(long) const { return 1; } };
template <class T, class = void> struct hash_ { static constexpr int value = 0; };
template <class T> struct hash_<T, V<decltype(H<T>()(dv<const T &>()))>> { static constexpr int value = 1; };
static_assert(hash_<int>::value == 0 && hash_<long>::value == 1, "");
int main() { return hash_<int>::value; }
