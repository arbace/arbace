struct B { friend int has(int); };
template <class T, class = void> struct has { static constexpr int v = 0; }; // error: redeclared as different kind of entity
