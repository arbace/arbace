struct A { private: using X = int; static constexpr int s() { return 0; } };
struct D : A {};
int main() { return (D::X(), D::s(), 1); } // error: is a private member of
