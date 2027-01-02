/* A structure laid over the bytes of a string literal (doc/core/SPEC.md §15.3): a member by an arrow, of the second structure too, a part of a member, a bit-field, a copy of the whole. A tide table's entries as the printer
   sent them. Judged with object-literal-arrow.main.c. Arbace's own. */
/* c2r-flags: -fno-strict-aliasing */
/* c2r-mutant: literal-cast */
/* c2r-mutant-refused: an arrow of no pointer */
struct tide { unsigned short at; unsigned char port[2]; unsigned int height : 11, spring : 1, moon : 4; };
#define TABLE "\x10\x05" "CK" "\x2c\x0b\0\0" "\x1e\x0b" "GW" "\x41\x91\0\0"
int first(void) { return ((struct tide *)TABLE)->at * 10 + ((const struct tide *)TABLE)->spring; }
int next(int i) { return (((struct tide *)TABLE) + i)->height * 100 + ((struct tide *)TABLE)[i].moon; }
int port(void) { return ((struct tide *)TABLE)->port[1] * 1000 + (*((struct tide *)TABLE + 1)).port[0]; }
int whole(void) { struct tide t = *(struct tide *)TABLE; return t.height + t.port[0]; }
