/* Features of a processor of our own (test/asm/genmake_check.ae). */
#ifndef FEATURES_H
#define FEATURES_H
#define NCAPINTS	4	/* words */
#define NBUGINTS	1

#define X86_FEATURE_OAR		( 0*32+ 0) /* "oar" rows */
#define X86_FEATURE_SAIL	(0*32+30)	/* wind */
#define X86_FEATURE_RUDDER	( 1*32+ 7)
/* #define X86_FEATURE_ANCHOR	( 1*32+ 8) not yet */
#define X86_FEATURE_COMPASS_WITH_A_LONG_NAME	( 3*32+ 1)
#define X86_FEATURE_LANTERN_WITH_A_LONG_NAME	( 3*32+ 2)
#define X86_FEATURE_LAMPS_ALL_ON	( 3*32+ 3)
#define X86_FEATURE_HAMMOCK_WITH_A_LONG_NAME	( 3*32+ 9)
#define X86_FEATURE_A_NAME_OF_SIXTY_FIVE_LETTERS_WITH_WHICH_THE_LINE_WOULD_BE_78_LONG	( 1*32+ 9)
#define X86_FEATURE_KEEL	( 2*32+ 4) /* asked by nobody */
#endif
