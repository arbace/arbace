// cpp-right-1225: a declared weak_ordering over members with == and < alone, each called once in order
#include <compare>
extern "C" int printf(const char*,...);struct L{int v;bool operator<(const L&o)const{printf("l%d%d ",v,o.v);return v<o.v;}bool operator==(const L&o)const{return v==o.v;}}; struct M{L l,k,w[2];std::weak_ordering operator<=>(const M&)const=default;};int main(){M m{{1},{2}},n{{1},{0}},q{{1},{2},{{3},{4}}},r{{1},{2},{{3},{5}}};printf("%d\n",(q<=>r)<0);printf("%d\n",(m<=>n)>0);}
