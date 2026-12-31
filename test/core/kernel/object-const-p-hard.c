/* What __builtin_constant_p says of questions that are nearly constant, each asked in up to six places: in a file-scope initializer, for an enumerator, in the choice of __builtin_choose_expr at file scope and inside a function, in a function's body, and in the initializer of a block's static object. The answers differ from place to place, and by small things. What's left of an object's address by 4 is known as an unsigned number, but as a signed one only if it's compared with 0, by `==`, `!=`, `!` or a condition; by 3, by more than the object's alignment, or for a function's address it isn't known at all. A const object's value is known when a comparison of numbers asks for it, and not when it leads to an address that's compared with another (though the distance of two such addresses is known if it's compared with a number, and isn't bare), nor behind __builtin_expect or __builtin_abs, unless the comparison stands inside of them; for an enumerator it's never known. (That an address isn't null needs no value: known everywhere.) A string's last letter and the 0 that closes it are known under `!` or `== 0` in an initializer and to a choice at file scope, not to an enumerator nor to a choice inside a function; a bare letter, a zero behind the closing one, anything past the array, and every letter of a wide string aren't.
   Nothing here is read past its end when the program runs: __builtin_constant_p doesn't evaluate what it's asked, although -fsanitize=undefined, from -O1 on, reports the indices past the end in till_on_titles. Every object that's asked about has an initializer. An enumerator, or the choice, takes a constant only, so there it's the answer that stands, never the expression asked about. Only what gcc 15.2 for aarch64 and for x86-64 answers alike at -O0, -O2 and -Os is asked, so the lists that not every place asks say which do: inside a function gcc knows more as soon as it optimizes, a const object's value, a letter, the bare remainder by 4. -fno-delete-null-pointer-checks makes no difference.
   A cinema: seats, lamps and titles, asked about on the board outside, in the printed programme, by the ushers, at the till and on a pinned notice. Judged with object-const-p-hard.main.c, which prints every answer. Arbace's own, EPL-1.0. */
/* c2r-mutant: const-p-rest */
/* c2r-mutant: const-p-below */
/* c2r-mutant: const-p-past */
/* c2r-mutant: const-p-argument */
struct answer { const char *question; int yes; };
struct seat { long number; int row, taken; };

static struct seat stalls[6] = { { 1, 1, 0 }, { 2, 1, 1 }, { 3, 2, 0 }, { 4, 2, 0 }, { 5, 3, 1 }, { 6, 3, 0 } };
static struct seat lodge = { 100, 9, 1 };
static int lamps[4] = { 60, 60, 40, 25 };
/* the seat by the aisle and the one by the door, what the cinema owes, and how far one steps in */
static const int aisle = 2, door = 1, owed = -7;
static const long steps = 2;
static const char tonight[] = "Sunrise", stub[12] = "row 7";
static const __WCHAR_TYPE__ neon[] = L"KINO", frame[8] = L"FIN";
_Static_assert(_Alignof(struct seat) == 8 && sizeof(struct seat) == 16 && _Alignof(int) == 4, "what the seats and the lamps ask for");

void dim_the_lights(int by)
{
	for (int i = 0; i < 4; i++) lamps[i] -= by;
}
int take_a_seat(int i)
{
	int was = stalls[i].taken;
	stalls[i].taken = 1;
	return was + lodge.taken;
}

/* 1. what's left of an address. Everywhere: */
#define SEATS(ASK) \
	ASK(lodge_by_4_as_condition, (long)&lodge % 4 ? 5 : 6) \
	ASK(lodge_by_8_not, !((long)&lodge % 8)) \
	ASK(lodge_by_4_isnt_0, (long)&lodge % 4 != 0) \
	ASK(lodge_by_4_is_0, (long)&lodge % 4 == 0) \
	ASK(lodge_unsigned_by_4, (unsigned long)&lodge % 4) \
	ASK(lodge_unsigned_by_4_not, !((unsigned long)&lodge % 4)) \
	ASK(lodge_by_8_is_0, (long)&lodge % 8 == 0) \
	ASK(lodge_unsigned_by_8, (unsigned long)&lodge % 8) \
	ASK(lodge_unsigned_by_64_is_0, (unsigned long)&lodge % 64 == 0) \
	ASK(lodge_by_3, (long)&lodge % 3) \
	ASK(lodge_by_3_is_0, (long)&lodge % 3 == 0) \
	ASK(lodge_unsigned_by_3, (unsigned long)&lodge % 3) \
	ASK(second_lamp_by_4_is_0, (long)&lamps[1] % 4 == 0) \
	ASK(second_lamp_unsigned_by_4, (unsigned long)&lamps[1] % 4) \
	ASK(dimmer_by_4, (long)dim_the_lights % 4) \
	ASK(dimmer_by_4_is_0, (long)dim_the_lights % 4 == 0) \
	ASK(dimmer_unsigned_by_4, (unsigned long)dim_the_lights % 4) \
	ASK(dimmer_unsigned_by_4_not, !((unsigned long)dim_the_lights % 4))
/* everywhere but at the till (where gcc for x86-64, once it optimizes, puts `lodge` at a multiple of 16 and knows it): */
#define SEATS_NOT_AT_THE_TILL(ASK) \
	ASK(lodge_by_4, (long)&lodge % 4) \
	ASK(lodge_by_16_is_0, (long)&lodge % 16 == 0) \
	ASK(lodge_unsigned_by_16, (unsigned long)&lodge % 16) \
	ASK(second_lamp_unsigned_by_8, (unsigned long)&lamps[1] % 8)

/* 2. a way to a seat, by a number that stands in a const object, and another seat. Everywhere: */
#define WAYS(ASK) \
	ASK(third_seat_is_third, &stalls[2] == stalls + 2) \
	ASK(third_seat_is_lodge, &stalls[2] == &lodge) \
	ASK(third_seat_before_last, &stalls[2] < &stalls[5]) \
	ASK(from_second_to_third, &stalls[2] - &stalls[1]) \
	ASK(aisle_seat_is_there, &stalls[aisle] != 0) \
	ASK(aisle_seat_not, !&stalls[aisle])
/* on the board, in the programme, by the usher at the door and on the notice: */
#define WAYS_BY_A_COMPARISON(ASK) \
	ASK(seat_by_aisle_is_2, &stalls[aisle == 2] == &stalls[1]) \
	ASK(seat_by_aisle_over_door, &stalls[aisle > door] == &stalls[1]) \
	ASK(from_door_to_aisle_is_1, &stalls[aisle] - &stalls[door] == 1)
/* on the board, in the programme and by the usher at the door: */
#define WAYS_BY_VALUE(ASK) \
	ASK(aisle_seat_is_third, &stalls[aisle] == &stalls[2]) \
	ASK(aisle_seat_is_first, &stalls[aisle] == &stalls[0]) \
	ASK(aisle_seat_is_lodge, &stalls[aisle] == &lodge) \
	ASK(aisle_seat_before_last, &stalls[aisle] < &stalls[5]) \
	ASK(some_steps_in_is_third, stalls + steps == &stalls[2]) \
	ASK(a_door_from_the_lodge, &lodge + door == &lodge + 1) \
	ASK(from_door_to_aisle, &stalls[aisle] - &stalls[door])

/* 3. what's likely, and what's owed. Everywhere: */
#define LUCK(ASK) \
	ASK(likely_literal, __builtin_expect(2, 2)) \
	ASK(size_of_a_literal, __builtin_abs(-7)) \
	ASK(size_of_a_literal_is_7, __builtin_abs(-7) == 7)
/* on the board, in the programme, by the usher at the door and on the notice: */
#define LUCK_BY_A_COMPARISON(ASK) \
	ASK(aisle_is_2, aisle == 2) \
	ASK(likely_that_aisle_is_2, __builtin_expect(aisle == 2, 1)) \
	ASK(likely_that_aisle_is_2_is_1, __builtin_expect(aisle == 2, 1) == 1) \
	ASK(likely_that_aisle_is_2_isnt_0, __builtin_expect(aisle == 2, 1) != 0) \
	ASK(size_of_in_debt, __builtin_abs(owed < 0)) \
	ASK(size_of_in_debt_is_1, __builtin_abs(owed < 0) == 1)
/* on the board, in the programme and by the usher at the door: */
#define LUCK_BY_VALUE(ASK) \
	ASK(aisle_bare, aisle) \
	ASK(likely_aisle, __builtin_expect(aisle, 2)) \
	ASK(likely_aisle_is_2, __builtin_expect(aisle, 2) == 2) \
	ASK(size_of_owed, __builtin_abs(owed)) \
	ASK(size_of_owed_is_7, __builtin_abs(owed) == 7)

/* 4. the end of a title. Everywhere: */
#define TITLES(ASK) \
	ASK(faust, "Faust") \
	ASK(faust_from_third_letter, "Faust" + 2) \
	ASK(faust_length, __builtin_strlen("Faust")) \
	ASK(faust_past_not, !"Faust"[6]) \
	ASK(faust_past_is_0, "Faust"[6] == 0) \
	ASK(tonight_bare, tonight) \
	ASK(tonight_length, __builtin_strlen(tonight)) \
	ASK(tonight_past_not, !tonight[8]) \
	ASK(tonight_past_is_0, tonight[8] == 0) \
	ASK(stub_past_not, !stub[12]) \
	ASK(ufa, L"UFA") \
	ASK(ufa_past_not, !L"UFA"[4]) \
	ASK(neon_past_is_0, neon[5] == 0) \
	ASK(frame_past_not, !frame[8])
/* everywhere but at the till: */
#define TITLES_NOT_AT_THE_TILL(ASK) \
	ASK(faust_last, "Faust"[4]) \
	ASK(faust_last_not, !"Faust"[4]) \
	ASK(faust_last_is_0, "Faust"[4] == 0) \
	ASK(faust_end_not, !"Faust"[5]) \
	ASK(faust_end_is_0, "Faust"[5] == 0) \
	ASK(tonight_last, tonight[6]) \
	ASK(tonight_last_not, !tonight[6]) \
	ASK(tonight_last_is_0, tonight[6] == 0) \
	ASK(tonight_end_not, !tonight[7]) \
	ASK(tonight_end_is_0, tonight[7] == 0) \
	ASK(stub_last_not, !stub[4]) \
	ASK(stub_end_not, !stub[5]) \
	ASK(stub_behind_the_end_not, !stub[6]) \
	ASK(stub_behind_the_end_is_0, stub[6] == 0) \
	ASK(stub_at_its_edge_not, !stub[11]) \
	ASK(ufa_last_not, !L"UFA"[2]) \
	ASK(ufa_end_not, !L"UFA"[3]) \
	ASK(neon_last_is_0, neon[3] == 0) \
	ASK(neon_end_is_0, neon[4] == 0) \
	ASK(frame_end_not, !frame[3]) \
	ASK(frame_behind_the_end_not, !frame[4])

/* who asks for what */
#define ON_THE_NOTICE(ASK) SEATS(ASK) SEATS_NOT_AT_THE_TILL(ASK) WAYS(ASK) WAYS_BY_A_COMPARISON(ASK) LUCK(ASK) LUCK_BY_A_COMPARISON(ASK) TITLES(ASK) TITLES_NOT_AT_THE_TILL(ASK)
#define ALL(ASK) ON_THE_NOTICE(ASK) WAYS_BY_VALUE(ASK) LUCK_BY_VALUE(ASK)
#define THE_LAST { 0, 0 }

/* the board outside: a file-scope initializer */
#define ON_THE_BOARD(name, what) { #name, __builtin_constant_p(what) },
const struct answer board[] = { ALL(ON_THE_BOARD) THE_LAST };

/* the printed programme: an enumerator for each answer */
#define PRINTED(name, what) printed_##name = __builtin_constant_p(what),
enum programme { ALL(PRINTED) pages = 4 };
#define READ_OUT(name, what) { #name, printed_##name },
const struct answer programme[] = { ALL(READ_OUT) THE_LAST };

/* the usher at the door: a choice at file scope */
#define AT_THE_DOOR(name, what) { #name, __builtin_choose_expr(__builtin_constant_p(what), 1, 0) },
const struct answer usher_at_the_door[] = { ALL(AT_THE_DOOR) THE_LAST };

/* the usher inside: a choice in a function */
#define INSIDE(name, what) *a++ = (struct answer){ #name, __builtin_choose_expr(__builtin_constant_p(what), 1, 0) };
struct answer *usher_shows_seats(struct answer *a) { SEATS(INSIDE) SEATS_NOT_AT_THE_TILL(INSIDE) return a; }
struct answer *usher_shows_ways(struct answer *a) { WAYS(INSIDE) return a; }
struct answer *usher_shows_luck(struct answer *a) { LUCK(INSIDE) return a; }
struct answer *usher_shows_titles(struct answer *a) { TITLES(INSIDE) TITLES_NOT_AT_THE_TILL(INSIDE) return a; }

/* the till: a function's body */
#define AT_THE_TILL(name, what) *a++ = (struct answer){ #name, __builtin_constant_p(what) };
struct answer *till_on_seats(struct answer *a) { SEATS(AT_THE_TILL) return a; }
struct answer *till_on_ways(struct answer *a) { WAYS(AT_THE_TILL) return a; }
struct answer *till_on_luck(struct answer *a) { LUCK(AT_THE_TILL) return a; }
struct answer *till_on_titles(struct answer *a) { TITLES(AT_THE_TILL) return a; }

/* the notice: the initializer of a block's static object */
const struct answer *notice(void)
{
	static const struct answer pinned[] = { ON_THE_NOTICE(ON_THE_BOARD) THE_LAST };
	return pinned;
}
