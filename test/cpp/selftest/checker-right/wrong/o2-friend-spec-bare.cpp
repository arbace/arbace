template <class T> struct B { int k; }; struct C { friend struct B; };
// error: template argument required for 'struct B'
