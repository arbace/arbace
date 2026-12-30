/* _Pragma is a defined name, until it is undefined. */
#if !defined _Pragma || !defined(_Pragma)
#error none
#endif
#ifdef _Pragma
int there;
#endif
#undef _Pragma
#ifndef _Pragma
int gone;
#endif
