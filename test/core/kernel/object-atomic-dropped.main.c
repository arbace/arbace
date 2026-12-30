/* object-atomic-dropped.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
void names(_Atomic int *p);
void casts(_Atomic int *p);
int main(void)
{
	_Atomic int v = 1;
	names(&v);
	casts(&v);
	return 0;
}
