// std: gnu++23
// cpp-narrow-targs-1224: a control, its narrowing arguments not declared as errors: it must fail
template <bool b> struct Z {}; Z<2> z;
int a[1.0];
