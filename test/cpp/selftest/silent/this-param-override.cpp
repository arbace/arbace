struct B{virtual int f(){return 1;}};struct D:B{int f(this D&d){return 2;}};int main(){D d;return d.f();}
