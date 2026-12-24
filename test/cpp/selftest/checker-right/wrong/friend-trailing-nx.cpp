class Q { static const bool v = true; friend void h() noexcept(noexcept(int(1))); }; void k() noexcept(Q::v) { } int main() { k(); } // error: private member
