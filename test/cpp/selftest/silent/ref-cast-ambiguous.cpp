struct M{int v;};struct N1:M{int a;};struct N2:M{int b;};struct R{N1*p;N2*q;operator N1&()const{return *p;}operator N2&()const{return *q;}};int main(){N1 a;N2 b;R r{&a,&b};return ((M&)r).v;}
