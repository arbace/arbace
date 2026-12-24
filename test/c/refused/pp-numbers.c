/* { dg-do preprocess } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: the numbers and operators of an #if, their errors in the words of gcc. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
#if 0x /* { dg-error "invalid suffix .x. on integer constant" } */
#endif
#if 0b2 /* { dg-error "invalid suffix .b2. on integer constant" } */
#endif
#if 0b12 /* { dg-error "invalid digit .2. in binary constant" } */
#endif
#if 08 /* { dg-error "invalid digit .8. in octal constant" } */
#endif
#if 0o8 /* { dg-error "invalid digit .8. in octal constant" } */
#endif
#if 1x /* { dg-error "invalid suffix .x. on integer constant" } */
#endif
#if 1lL /* { dg-error "invalid suffix .lL. on integer constant" } */
#endif
#if 1lul /* { dg-error "invalid suffix .lul. on integer constant" } */
#endif
#if 1Wb /* { dg-error "invalid suffix .Wb. on integer constant" } */
#endif
#if 1z /* { dg-error "invalid suffix .z. on integer constant" } */
#endif
#if 1i /* { dg-error "imaginary number in preprocessor expression" } */
#endif
#if 1.0 /* { dg-error "floating constant in preprocessor expression" } */
#endif
#if 1e3 /* { dg-error "floating constant in preprocessor expression" } */
#endif
#if 0x1p3 /* { dg-error "floating constant in preprocessor expression" } */
#endif
#if 0x1.8 /* { dg-error "hexadecimal floating constants require an exponent" } */
#endif
#if 1e /* { dg-error "exponent has no digits" } */
#endif
#if 1f /* { dg-error "invalid suffix .f. on integer constant" } */
#endif
#if '' /* { dg-error "empty character constant" } */
#endif
#if u8'ab' /* { dg-error "multi-character literal cannot have an encoding prefix" } */
#endif
#if 1u
#endif
#if 1wb
#endif
#if 0o17
#endif
#if 1'0
#endif
#if 99999999999999999999
#endif
#if 'ab' == 24930
#endif
#if (4 >> -1) == 8 && (4 << -1) == 2
#endif
#if 1 ? 2, 3 : 4
#endif
#if a(1) /* { dg-error "missing binary operator before token ...|unexpected" } */
#endif
#if 1 || a(1) /* { dg-error "missing binary operator before token ...|unexpected" } */
#endif
#if 1 # 2 /* { dg-error "missing binary operator before token .#.|unexpected .#." } */
#endif
#if 1''0 /* { dg-error "adjacent digit separators" } */
#endif
