#define GENERATED 1
#if defined(__code_model_kernel__) && !defined __code_model_small__ && __SIZEOF_WCHAR_T__ == 2
int model = GENERATED;
#else
#error the code model
#endif
