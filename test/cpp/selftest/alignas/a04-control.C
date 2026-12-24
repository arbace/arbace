// cpp-alignas-1224: a control: the judge must see the alignment 24 that no line of this file expects refused.
// std: gnu++23
struct C { alignas(sizeof 0 * 6) int b; };
