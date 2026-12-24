template<class T> int f(void() noexcept(T::value)) = delete; template<class T> int f(...); struct B { static bool value; }; int main() { return sizeof(f<B>(nullptr)); }
