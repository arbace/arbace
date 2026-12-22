// std: gnu++20
// queue 872: a parameter's name in a type stays when what follows the list uses it
// text: {:unaccounted 5, :type 1}
long n = 0;
int (*a)(char n) noexcept(sizeof(n) == 1) = nullptr;
using U = int (*)(char n) noexcept(sizeof(n) == 1);
typedef int (*P)(char n) noexcept(sizeof(n) == 1);
auto (*t)(char n) -> decltype(n) = nullptr;
int (*u)(int k, int) = nullptr;
void g(int (*p)(char n) noexcept(sizeof(n) == 1)) { }
struct S
{
    int (*q)(char n) noexcept(sizeof(n) == 1) = nullptr;
};
int main()
{
    auto p = new (int (*[1])(int));
    delete[] p;
    return noexcept(a('a')) && noexcept(U(nullptr)('a')) && noexcept(P(nullptr)('a')) && noexcept(S().q('a')) && sizeof(t('a')) == 1 && !u ? 0 : 1;
}
