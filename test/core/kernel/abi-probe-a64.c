/* The fixture of bin/core-kernel c2r-abi-probe --a64 (doc/core/SPEC.md §15.47): types alone, by what AAPCS64 asks of a structure at a call: its bytes (up to
   8, up to 16, more), its alignment and what gives it, bit-fields, unions, members of no size. The probe makes from them how they are asked. A control is one
   planted fault of c2r's that must show in its own part. Arbace's own, EPL-1.0. */
/* c2r-flags: --target=aarch64-linux-gnu -std=gnu11 -funsigned-char -ffreestanding -mgeneral-regs-only -fms-extensions -fshort-wchar -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-common -fstrict-flex-arrays=3 -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* abi-mutant: by-value 2 struct by_member,struct by_member_one */
#define BYTES(n) struct b##n { unsigned char v[n]; };
BYTES(1) BYTES(2) BYTES(3) BYTES(4) BYTES(5) BYTES(6) BYTES(7) BYTES(8) BYTES(9) BYTES(11) BYTES(12) BYTES(15) BYTES(16) BYTES(17) BYTES(24) BYTES(31) BYTES(32) BYTES(33) BYTES(64)
struct none { };
struct halves { unsigned short v[3]; };
struct words { int v[3]; };
struct longs { long a, b; };
struct three { long a, b, c; };
struct four { long a, b, c, d; };
struct byte_int { unsigned char kind; int n; };
struct int_byte { int n; unsigned char kind; };
struct ptr_int { void *at; int n; };
struct ptr_byte { void *at; unsigned char k; };
struct byte_long { signed char k; long v; };
struct byte_long_byte { unsigned char k; long v; unsigned char l; };
struct call { long (*fn)(int, void *); void *arg; };
struct truth { _Bool a; unsigned short b; _Bool c; };
struct tight { unsigned char k; long v; } __attribute__((packed));
struct tight_two { unsigned char k; int v; unsigned short w; } __attribute__((packed));
struct loose { unsigned char k; int v; } __attribute__((packed, aligned(2)));
/* what no member holds stands first, between or last */
struct before { struct none n; long a; };
struct between { int a; struct none n; int b; };
struct after { long a, b; struct none n; };
struct only_none { struct none a, b; };
struct open { long n; int used; unsigned short item[]; };
/* bit-fields */
struct bits { unsigned a : 3, b : 11, : 2; signed c : 5; _Bool on : 1; };
struct bits_long { unsigned long a : 40, b : 24; long c : 60; };
struct bits_over { unsigned a : 30, b : 30, c : 30; };
struct bits_new { unsigned char a : 3; unsigned : 0; unsigned char b : 3; };
struct bits_byte { unsigned char a : 3; unsigned short b : 9; unsigned char c; };
struct bits_tight { unsigned char k; unsigned a : 5, b : 20; unsigned char l; } __attribute__((packed));
/* 16 bytes of alignment, by what the structure holds, by its own word, lowered */
struct wide { __int128 v; };
struct wide_empty { __int128 z[0]; long a, b; };
struct wide_empty_one { __int128 z[0]; long a; };
struct wide_low { __int128 v; } __attribute__((packed));
struct wide_deep { struct wide in; };
struct wide_more { __int128 v; long a; };
struct own16 { long a, b; } __attribute__((aligned(16)));
struct own16_one { long a; } __attribute__((aligned(16)));
struct own32 { long a, b; } __attribute__((aligned(32)));
struct holds_own16 { struct own16 in; };
struct by_member { long a __attribute__((aligned(16))); long b; };
struct by_member_one { int a __attribute__((aligned(16))); };
/* under #pragma pack: lowered to 4, to 8 (an __int128, and one a member's `aligned` raises), and one byte's */
#pragma pack(4)
struct pack_four { int a; long b; };
#pragma pack(8)
struct pack_wide { __int128 v; };
struct pack_member { long a __attribute__((aligned(16))); };
#pragma pack(1)
struct pack_one { unsigned char k; unsigned short h; unsigned n; };
#pragma pack()
union word { long l; struct { short lo; char mid; } p; unsigned char b[8]; };
union small { unsigned char k; unsigned short h; };
union odd { unsigned char b[12]; long l; };
union uneven { unsigned char b[11]; int i; };
union wide_or { __int128 v; long w[2]; };
union big { long w[3]; void *p; };
struct nested { struct byte_int a; union small s; };
struct array { struct { unsigned char t; unsigned short v; } e[3]; };
struct of_unions { union word a, b; };
struct late { unsigned first, second; long third; };
typedef struct { int n; } one_t;
typedef struct { unsigned long half[2]; } halved_t;
typedef struct { unsigned long only; } lone_t;
enum state { OFF, ON, GONE = -1 };
enum small_state { NONE, SOME = 200 } __attribute__((packed));
enum far { NEAR = 1, FAR = 1ul << 40 };
#define B(n) struct b##n pass_b##n(struct b##n);
B(1) B(2) B(3) B(4) B(5) B(6) B(7) B(8) B(9) B(11) B(12) B(15) B(16) B(17) B(24) B(31) B(32) B(33) B(64)
#define S(n) struct n pass_s_##n(struct n);
#define U(n) union n pass_u_##n(union n);
S(halves) S(words) S(longs) S(three) S(four) S(byte_int) S(int_byte) S(ptr_int) S(ptr_byte) S(byte_long) S(byte_long_byte) S(call) S(truth) S(tight) S(tight_two) S(loose)
S(before) S(between) S(after) S(open) S(bits) S(bits_long) S(bits_over) S(bits_new) S(bits_byte) S(bits_tight)
S(wide) S(wide_empty) S(wide_empty_one) S(wide_low) S(wide_deep) S(wide_more) S(own16) S(own16_one) S(own32) S(holds_own16) S(by_member) S(by_member_one) S(pack_four) S(pack_wide) S(pack_member) S(pack_one)
U(word) U(small) U(odd) U(uneven) U(wide_or) U(big) S(nested) S(array) S(of_unions) S(late)
one_t pass_one(one_t); halved_t pass_halved(halved_t); lone_t pass_lone(lone_t);
enum small_state pass_small(enum state, enum small_state, enum far);
/* (one object that names them all: gcc's BTF tells what is used) */
void *const passed[] = {
  pass_b1, pass_b2, pass_b3, pass_b4, pass_b5, pass_b6, pass_b7, pass_b8, pass_b9, pass_b11, pass_b12, pass_b15, pass_b16, pass_b17, pass_b24, pass_b31,
  pass_b32, pass_b33, pass_b64, pass_s_halves, pass_s_words, pass_s_longs, pass_s_three, pass_s_four, pass_s_byte_int, pass_s_int_byte, pass_s_ptr_int,
  pass_s_ptr_byte, pass_s_byte_long, pass_s_byte_long_byte, pass_s_call, pass_s_truth, pass_s_tight, pass_s_tight_two, pass_s_loose, pass_s_before,
  pass_s_between, pass_s_after, pass_s_open, pass_s_bits, pass_s_bits_long, pass_s_bits_over, pass_s_bits_new, pass_s_bits_byte, pass_s_bits_tight,
  pass_s_wide, pass_s_wide_empty, pass_s_wide_empty_one, pass_s_wide_low, pass_s_wide_deep, pass_s_wide_more, pass_s_own16, pass_s_own16_one,
  pass_s_own32, pass_s_holds_own16, pass_s_by_member, pass_s_by_member_one, pass_s_pack_four, pass_s_pack_wide, pass_s_pack_member, pass_s_pack_one, pass_s_nested, pass_s_array, pass_s_of_unions, pass_s_late, pass_u_word,
  pass_u_small, pass_u_odd, pass_u_uneven, pass_u_wide_or, pass_u_big, pass_one, pass_halved, pass_lone,
  pass_small };
struct only_none none_of_it;
