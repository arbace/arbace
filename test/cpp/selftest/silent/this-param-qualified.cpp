struct S{int v;int a(this S&s)const{return 1;}};int main(){S s{1};return s.a();}
