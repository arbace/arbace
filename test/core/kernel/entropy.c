/* The objects C marks `latent_entropy`, which begin with bytes of the build's file (doc/core/SPEC.md §15.89), here a pack of cards: bin/core-kernel c2r-entropy-check prints this
   unit, its ID `lib-cards`, with a file of the bytes 0 to 63. Each line `drawn` is one of the Rust text's (spaces aside), its numbers computed by Python's hashlib from the
   SPEC's rule, not taken from a print; each line `row` one of the unit's table. PLAIN: the same C with nothing marked. Arbace's own, EPL-1.0. */
/* drawn: pub static mut shuffle: u64 = 13112703419962309051; */
/* drawn: static mut dealt: [u8; 41] = [39, 110, 240, 11, 26, 104, 25, 208, 166, 36, 54, 207, 7, 78, 28, 163, 170, 156, 28, 128, 127, 66, 252, 102, 213, 227, 168, 68, 107, 15, 105, 201, 219, 94, 175, 60, 248, 231, 84, 167, 163]; */
/* drawn: static mut fans: [[u8; 2]; 4] = [[167, 138], [87, 202], [195, 107], [213, 200]]; */
/* drawn: static mut bids: [i16; 5] = [-14602, 10059, 1883, -2247, -21651]; */
/* drawn: static mut stake: i32 = 1292807287; */
/* drawn: static mut held: hand = hand { won: 4466697113139843174, points: 63261, c2r_bf_0: [1], c2r_pad_0: [0; 1], card: 234601123 }; */
/* drawn: static c2r_static_dealer__deck: [u8; 52] = [75, 233, 133, 201, 214, 197, 116, 3, 64, 234, 6, 249, 122, 127, 145, 198, 148, 216, 204, 32, 57, 147, 244, 33, 24, 187, 74, 174, 173, 229, 116, 158, 140, 46, 194, 13, 165, 209, 0, 0, 134, 65, 162, 44, 72, 200, 5, 165, 131, 39, 220, 49]; */
/* drawn: static mut c2r_static_dealer__deck__2x: [u8; 3] = [27, 197, 55]; */
/* drawn: static mut c2r_static_player__deck: [u8; 3] = [102, 207, 85]; */
/* drawn: static mut joker: [u8; 5] = [0; 5]; */
/* drawn: static mut latent_entropy_of_none: u64 = 0; */
/* drawn: static mut house: u64; */
/* row: held 16 */
/* row: fans 8 */
/* row: dealt 41 */
/* row: stake 4 */
/* row: bids 10 */
/* row: shuffle 8 */
/* row: dealer.deck 52 */
/* row: dealer.deck 3 */
/* row: player.deck 3 */
#ifdef PLAIN
#define DRAWN
#else
#define DRAWN __attribute__((latent_entropy))
#endif
typedef unsigned char card;
extern void show(int player, card c);
extern void count(const void *, unsigned long);

/* structures of integers, one a bit-field; arrays, one of them of arrays; signed elements; a volatile scalar; the attribute first, and spelled with underscores */
struct hand { long won; unsigned short points; unsigned suits : 3; unsigned card; };
static struct hand held DRAWN;
static card joker[5], fans[4][2] DRAWN, dealt[41] DRAWN;
#ifdef PLAIN
static volatile int stake;
#else
static volatile int __attribute__((__latent_entropy__)) stake;
#endif
static DRAWN short bids[5];
/* a scalar that other units see; a declaration, which defines nothing here; and one named as if it were marked */
extern unsigned long house DRAWN;
unsigned long shuffle DRAWN;
static unsigned long latent_entropy_of_none;

/* one card after another from a pack in a section of its own, a jackpot of three from a second pack of that name */
void dealer(int players, int turns) {
  static const card deck[52] __attribute__((__section__(".rodata.cards"))) DRAWN;
  for (int k = 0; k < turns; k++) show(k % players, deck[(k * 5 + shuffle) % 52]);
  if (turns > 52) { static card deck[3] DRAWN; show(0, deck[players % 3]); deck[turns % 3]++; }
}
long player(int no) {
  static card deck[3] DRAWN;
  show(no, deck[no % 3]++); show(no, joker[no % 5]++); show(no, dealt[no % 41]++); show(no, fans[no & 3][1]--);
  bids[no % 5] += stake; stake -= no; held.won += held.card + held.suits + held.points; latent_entropy_of_none++;
  count(&held, sizeof held);
  return bids[0] + held.won + (long)(house + latent_entropy_of_none);
}
/* the code gcc's plugin writes into a function marked so is not made: said by the option's row */
DRAWN int marked(int v) { return v + 1; }
