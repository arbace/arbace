// std: c++98
// after-tag 269: GNU's __decltype keeps its spelling (decltype is C++11's: under C++98 the print did not compile)
int i;
__decltype(i) j;
struct S { __decltype(i) k; };
int main() { __decltype(j) m = 0; S s; s.k = m; return s.k; }
