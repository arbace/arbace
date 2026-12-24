typedef float V4 __attribute__((vector_size(16)));

typedef int I4 __attribute__((vector_size(16)));

V4
f(void)
{
    return __builtin_convertvector((I4){1, 2, 3, 4}, V4);
}
