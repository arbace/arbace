/* zlib 1.2.11 and the program named by PROGRAM as one translation unit, for the core's roads that take one file (the flat unit,
   cgo, c2r). Compiled with -I of a copy of its directory whose inftrees.h, inffast.h, inflate.h and gzguts.h (no include guard)
   begin with #pragma once, and -DPROGRAM. The .c files share a few macros' names. */
#include "adler32.c"
#undef DO1
#undef DO8
#undef DO16
#include "crc32.c"
#undef DO1
#undef DO8
#include "deflate.c"
#include "trees.c"
#include "inftrees.c"
#include "inffast.c"
#include "inflate.c"
#undef PULLBYTE
#undef NEEDBITS
#undef DROPBITS
#undef BITS
#undef INITBITS
#undef BYTEBITS
#undef CHECK2
#undef CHECK4
#include "zutil.c"
#include "compress.c"
#include "uncompr.c"
#include "gzlib.c"
#include "gzread.c"
#include "gzwrite.c"
#include "gzclose.c"
#include PROGRAM
