// a class's friend that is a specialization of a class template it derives from, [temp.friend]/1
template <class T> struct Cr { int g() { return static_cast<T *>(this)->z; } const T &s() const { return static_cast<const T &>(*this); } }; class Z2 : Cr<Z2> { friend struct Cr<Z2>; int z; int q() { return g() + s().z; } };
template <class T> struct Cp { int g() { return static_cast<T *>(this)->z; } }; class Z3 : public Cp<Z3> { friend struct Cp; int z; }; class Z4 : Cp<Z4> { friend Cp<Z4>; int z = 1; public: int q() { return g(); } }; class Z5 : Cp<Z5> { friend class Cp<Z5>; int z = 1; public: int q() { return g(); } }; int z(Z3 &a, Z4 &b, Z5 &c) { return a.g() + b.q() + c.q(); }
namespace n { template <class T> struct W { }; class X : W<int> { friend struct W<X>; friend class W<int>; friend struct W; friend W<char>; int z; }; } struct Y : n::W<char> { friend struct n::W<Y>; friend struct W<int>; friend struct n::W<char>; };
template <class T> struct G { friend struct G; friend class G<T *>; int k; }; G<int> a;
template <class T> struct H { int k; }; struct Hc : H<int> { struct Hd { friend struct H; friend class H<char>; int m; }; friend struct H<long>; friend class Hc::H; friend struct Hc::H<short>; int z; }; Hc c; Hc::Hd d;
struct He : Hc { friend struct H; friend struct H<He>; struct H *p; struct H<int> *q; int y; }; He e;
