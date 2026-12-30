#define one v5
#define two one
#define R(x) x
	umov w3, one.h[2]
	trn1 R(two).8b, one .8b, R(one).8b
