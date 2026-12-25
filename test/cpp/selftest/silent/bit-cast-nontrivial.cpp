// cpp-census-2-1225: a bit cast of a class that is not trivially copyable is an error for both compilers
struct V{V(const V&);int a;};int main(){int x=1;V&v=(V&)x;return __builtin_bit_cast(int,v);}
