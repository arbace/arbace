// masks of ours
#pragma masks
// part
// kind REQUIRED
// names:
//.
#define OUR_REQUIRED_0  0x00000000
#define OUR_REQUIRED_1  0x00000000
#define OUR_REQUIRED_2  0x00000000
#define OUR_REQUIRED_3  0x00000000
#define OUR_REQUIRED_HAS(n) ( \
	0 \
	| never(n) \
	)
// part
// kind DISABLED
// names:
//.
#define OUR_DISABLED_0  0x00000000
#define OUR_DISABLED_1  0x00000000
#define OUR_DISABLED_2  0x00000000
#define OUR_DISABLED_3  0x00000000
#define OUR_DISABLED_HAS(n) ( \
	0 \
	| never(n) \
	)
// end of ours
