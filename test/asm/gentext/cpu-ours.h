/* features of our own */
#define X86_FEATURE_A		( 1*32+ 2) /* "ab" short */
#define X86_FEATURE_BB		( 1*32+ 3) /* "Mixed_Case" shown small */
#define X86_FEATURE_QUIET	( 1*32+ 4) /* no name, "so" it isn't shown */
#define X86_FEATURE_EMPTY	( 1*32+ 5) /* "" an empty one */
# define X86_FEATURE_SPACED	( 1*32+ 6) /* "spaced" */
#define X86_FEATURE_TWENTY_ONE	( 1*32+ 7) /* "t1" */
#define X86_FEATURE_TWENTY__TWO	( 1*32+ 8) /* "t2" */
#define X86_FEATURE_THIS_ONE_IS_LONGER ( 1*32+ 9) /* "long" */
#define X86_BUG_X		X86_BUG( 0) /* "x" */
#define X86_BUG_UNNAMED		X86_BUG( 1) /* nothing */
#define X86_BUG_FIFTEEN		X86_BUG( 2) /* "f" */
#define X86_BUG_SIXTEEN_		X86_BUG( 3) /* "s" */
/* names that end on either side of a tab stop, which lies elsewhere than for the features */
#define X86_BUG_RUST	X86_BUG(10) /* "rust" */
#define X86_BUG_TORN_SAIL	X86_BUG(11) /* "torn" */
#define X86_BUG_LEAKY_PUMP	X86_BUG(12) /* "leaky" */
#define X86_BUG_RATS_IN_HOLD	X86_BUG(13) /* "rats" */
#define X86_BUG_LOST_COMPASS_	X86_BUG(14) /* "lost" */
#define X86_BUG_OF_A_LONGER_NAME	X86_BUG( 4) /* "l" */
