/* The address of a union's member whose number a caller asks for (doc/core/SPEC.md §15.25, "The address of a union's member"): printed as
   the pointer moved by bytes, which names no member, so the function is safe and the check of the members a safe function reads
   doesn't count it. A packet's words are read as they come, or as a letter's or a
   parcel's parts, a parcel's behind its stamp. Judged against gcc's object of this
   file (object-union-address.main.c). Arbace's own, EPL-1.0. */
/* c2r-mutant: union-address */
/* c2r-mutant-refused: in the safe fn */
struct packet {
	struct packet *behind;
	union {
		unsigned long word[7];
		struct {
			union { unsigned long part[4]; char text[32]; };
			long sum;
		} letter;
		struct {
			unsigned short stamp;
			union { unsigned long part[5]; void *held; };
		} parcel;
	};
};

enum { LETTER, PARCEL };

__attribute__((__noinline__)) unsigned long *parts_of(struct packet *p, int kind)
{
	return kind == LETTER ? p->letter.part : kind == PARCEL ? p->parcel.part : 0;
}
unsigned short *stamp_of(struct packet *p) { return &p->parcel.stamp; }
int has(struct packet *p, int kind) { return parts_of(p, kind) != 0; }
/* how much further a parcel's parts lie than a letter's */
unsigned long apart(struct packet *p) { return (unsigned long)p->parcel.part - (unsigned long)p->letter.part; }
/* where a part is, and what it is */
unsigned long both(struct packet *p) { return (unsigned long)&p->letter.part[2] % 8 * 1000 + p->letter.part[2]; }
/* the first byte and the last */
unsigned long local(unsigned long v)
{
	union { unsigned long all; unsigned char byte[8]; } u;
	const unsigned char *b = u.byte;
	u.all = v;
	return b[0] * 1000ul + b[7];
}
