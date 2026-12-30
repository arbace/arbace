/* error-place: the errors of the headers below stand in their own files (gcc's FILE:LINE), the main file's in it */
int before;
#include "a.h"
_Static_assert (sizeof (char) == 3, "main.c:4");
#include "deep/b.h"
