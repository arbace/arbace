// after-tag 401 finding 1: libcpp expands the operand of __has_attribute (PR63831, PR65238), the reader does not: it asks "d"
#define d deprecated
static_assert(__has_attribute(d), "");
int main() { return 0; }
