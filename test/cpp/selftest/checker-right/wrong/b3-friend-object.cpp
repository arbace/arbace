int nv; class C { friend decltype(nv) fr2; }; int main() { } // error: neither function nor member function
