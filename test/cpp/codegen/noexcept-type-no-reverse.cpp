// no conversion adds noexcept to a function pointer's type ([conv.fctptr]/1): `void (*)() noexcept` from a plain function is
// ill-formed, refused (g++ 15.2's "invalid conversion from 'void (*)()' to 'void (*)() noexcept'")
void gx() {}
void (*q)() noexcept = gx;
int main() { return 0; }
