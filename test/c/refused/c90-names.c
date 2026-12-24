/* { dg-do compile } */
/* { dg-options "-std=gnu90 -w" } */
/* c-names-1224: C89, C94 and gnu89 have no character past ASCII in an identifier (libcpp's extended_identifiers); a string or a comment may hold any: é */
char s[] = "é";
#define é 7 /* { dg-error "macro names must be identifiers" } */
int x = 1;
