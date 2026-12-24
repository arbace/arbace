// cpp-shared-ptr-1223: <memory> whole, against g++: which arguments shared_ptr, unique_ptr and weak_ptr take, and their work.
#include <memory>
extern "C" int printf(const char *, ...);
struct B { int b = 1; virtual ~B() {} }; struct D : B { int d = 2; }; int dels = 0; struct Del { template <class T> void operator()(T *p) const { dels++; delete p; } };
struct E : std::enable_shared_from_this<E> { int e = 7; std::shared_ptr<E> me() { return shared_from_this(); } };
#define C(...) (int)std::is_constructible_v<__VA_ARGS__>
#define V(...) (int)std::is_convertible_v<__VA_ARGS__>
#define A(...) (int)std::is_assignable_v<__VA_ARGS__>
using std::shared_ptr; using std::unique_ptr; using std::weak_ptr;
int main() {
  printf("%d%d%d%d%d%d%d%d\n", C(shared_ptr<int>, int *), C(shared_ptr<B>, D *), C(shared_ptr<D>, B *), C(shared_ptr<int>, long *), C(shared_ptr<int[]>, int *), C(shared_ptr<int>, unique_ptr<int>), C(shared_ptr<B>, shared_ptr<D>), C(shared_ptr<D>, shared_ptr<B>));
  printf("%d%d%d%d%d%d%d%d\n", C(unique_ptr<int>, int *), V(int *, unique_ptr<int>), C(unique_ptr<B>, unique_ptr<D>), C(unique_ptr<D>, unique_ptr<B>), C(unique_ptr<B>, unique_ptr<D> &), C(unique_ptr<int[]>, int *), C(unique_ptr<int, Del>, int *, Del), C(unique_ptr<int>, unique_ptr<int, Del>));
  printf("%d%d%d%d%d%d\n", C(weak_ptr<B>, shared_ptr<D>), C(shared_ptr<D>, weak_ptr<D>), V(weak_ptr<D>, shared_ptr<D>), A(shared_ptr<B> &, unique_ptr<D>), A(unique_ptr<B> &, unique_ptr<D>), A(unique_ptr<B> &, D *));
  shared_ptr<B> p(new D); shared_ptr<B> q = std::make_shared<D>(); unique_ptr<B> u = std::make_unique<D>(); shared_ptr<B> r = std::move(u); { shared_ptr<int> s(new int(4), Del{}); unique_ptr<int, Del> t(new int(5)); printf("%d%d\n", *s, *t); }
  auto d = std::dynamic_pointer_cast<D>(q); auto e = std::make_shared<E>(); auto f = e->me(); unique_ptr<int[]> g(new int[3]{1, 2, 3}); printf("%d%d%d%d%d%d%d\n", p->b, d->d, (int)!u, (int)r.use_count(), f->e, g[2], dels);
}
