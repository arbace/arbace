// three tables of names
#include <ours/names.h>
// the first
// for all
static const text our_names[WORDS] = { // a table
	<X86_FEATURE_A>			: "ab";
	<X86_FEATURE_BB>		: "mixed_case";
	<X86_FEATURE_EMPTY>		: "";
	<X86_FEATURE_SPACED>		: "spaced";
	<X86_FEATURE_TWENTY_ONE>	: "t1";
	<X86_FEATURE_TWENTY__TWO>	: "t2";
	<X86_FEATURE_THIS_ONE_IS_LONGER>: "long";
}; // of it
// the second
static const text our_faults[FAULTS] = { // a table
	<X86_BUG_X + OUR_WORDS>			: "x";
	<X86_BUG_FIFTEEN + OUR_WORDS>		: "f";
	<X86_BUG_SIXTEEN_ + OUR_WORDS>		: "s";
	<X86_BUG_RUST + OUR_WORDS>		: "rust";
	<X86_BUG_TORN_SAIL + OUR_WORDS>		: "torn";
	<X86_BUG_LEAKY_PUMP + OUR_WORDS>	: "leaky";
	<X86_BUG_RATS_IN_HOLD + OUR_WORDS>	: "rats";
	<X86_BUG_LOST_COMPASS_ + OUR_WORDS>	: "lost";
	<X86_BUG_OF_A_LONGER_NAME + OUR_WORDS>	: "l";
}; // of it
// the third
// it is for guests
#if GUESTS
#include <ours/guests.h>
// and no more
static const text our_guests[GUEST_WORDS] = { // a table
	<VMX_FEATURE_G>			: "g";
}; // of it
#endif // guests
