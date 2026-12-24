// cpp-headers-7-1224: a58e's programs u2 to u7, v2 and v3 of its reading of 9a2d8ea7c3, each its own function: init-captures
// and init-capture packs named in a decltype inside their lambdas, `static_cast<decltype(u)>(u)`, in a nested lambda's
// init-capture and its fold, and in sizeof: both compilers' output of each (main's runs, 2026-12-24). Before, u4, u7, v2 and v3
// refused, "conversion from int to" the decltype left dependent.
extern "C" int printf(const char*,...);
template<class...A>int u2(A...a){return [...u=a]{return [...w=static_cast<const A&>(u)]{return (0+...+w);}();}();}
template<class...A>int u3(A...a){return [...u=a]{return [...w=u]{return (0+...+w);}();}();}
template<class...A>int u4(A...a){return [...u=a]{return [...w=static_cast<decltype(u)>(u)]{return (0+...+w);}();}();}
template<class...A>int u5(A...a){return [...u=static_cast<decltype(a)&&>(a)]{return (0+...+u);}();}
template<class...A>int u6(A...a){return [...u=a]()mutable{return [...w=static_cast<A&&>(u)]{return (0+...+w);};}()();}
template<class...A>int u7(A...a){return [...u=a]{return [&]{return (0+...+(static_cast<decltype(u)>(u)+(int)sizeof(decltype(u))));}();}();}
template<class...A>int v3(A...a){return [...u=a]{return (0+...+static_cast<decltype(u)>(u));}();}
int v2(){auto f=[y=5]{return [z=static_cast<decltype(y)>(y)]{return z;}();};return f();}
int main(){printf("%d %d %d %d %d %d %d %d\n",u2(1,2),u3(1,2),u4(1,2),u5(1,2),u6(1,2),u7(1,2),v2(),v3(1,2));}
