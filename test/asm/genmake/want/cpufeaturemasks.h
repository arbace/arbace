// masks of ours
#pragma masks
// part
// kind REQUIRED
// names:
// OAR SAIL COMPASS_WITH_A_LONG_NAME LANTERN_WITH_A_LONG_NAME LAMPS_ALL_ON,
// HAMMOCK_WITH_A_LONG_NAME.
#define OUR_REQUIRED_0  0x40000001
#define OUR_REQUIRED_1  0x00000000
#define OUR_REQUIRED_2  0x00000000
#define OUR_REQUIRED_3  0x0000020e
#define OUR_REQUIRED_HAS(n) ( \
	0 \
	| (word(n) == 0 && OUR_REQUIRED_0) \
	| (word(n) == 3 && OUR_REQUIRED_3) \
	| never(n) \
	)
// part
// kind DISABLED
// names:
// RUDDER,
// A_NAME_OF_SIXTY_FIVE_LETTERS_WITH_WHICH_THE_LINE_WOULD_BE_78_LONG.
#define OUR_DISABLED_0  0x00000000
#define OUR_DISABLED_1  0x00000280
#define OUR_DISABLED_2  0x00000000
#define OUR_DISABLED_3  0x00000000
#define OUR_DISABLED_HAS(n) ( \
	0 \
	| (word(n) == 1 && OUR_DISABLED_1) \
	| never(n) \
	)
// end of ours
