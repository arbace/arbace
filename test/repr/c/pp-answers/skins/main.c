/* A game's skins: skins/today is a link to the one in use, in the archive, and what lies above it there is the archive's palette, not the one
   beside the link. The directory lost is gone, so nothing is found by way of it. */
#include "skins/today/colors.h"
#if __has_include(<colors.h>) || __has_include("lost/../archive/palette.h")
#error by way of a directory that is gone
#endif
#include "archive/winter/../names.h"
unsigned sky = SKY, snow = SNOW;
const char *skin = NAME;
