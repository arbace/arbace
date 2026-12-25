// return-type-header.cpp's base, and a class of the same name local to a function here, which is not the base
struct Base { virtual Base *f(); virtual int g(); };
inline int in() { struct Other { virtual long f() { return 0; } } o; return (int)o.f(); }
struct Other { };
