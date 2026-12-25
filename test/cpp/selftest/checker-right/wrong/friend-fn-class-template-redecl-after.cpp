template <class, class> struct has;
struct B { friend int has(int); }; // error: redeclared as different kind of entity
