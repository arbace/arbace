/* The bytes of an array inside a union or structure that has no name of its own (doc/core/SPEC.md §15.56). gcc goes up from the array: through unions, one structure
   that it ends, and unions again; where that is the whole way to the object, the array may go on as far as the object does, the old way
   to write a trailing array beside other shapes. Else the array's own bytes are all. c2r looked for the member's name among the outer
   structure's own, found none, and gave a trailing array its written length, a check that stops a sound program. Judged with
   object-bytes-anonymous.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-anonymous */
#define PART(p) ((long)__builtin_object_size(p, 1))
struct note { int kind; union { char text[4]; int code; }; };
struct card { int kind; union { char text[4]; int code; }; int sum; };
struct pack { int kind; union { struct { int more; char deep[4]; }; int words[3]; }; };
struct pair { int kind; struct { int more; char deep[4]; }; };
union form { int kind; union { char text[8]; int words[4]; }; };
struct note one;

void sizes(long *a, struct note *n, struct card *c, struct pack *k, struct pair *r, union form *f)
{
	a[0] = PART(n->text); a[1] = PART(n->text + 1); a[2] = PART(c->text); a[3] = PART(k->deep); a[4] = PART(r->deep); a[5] = PART(f->text); a[6] = PART(one.text); a[7] = PART(&c->code);
}
/* (through a pointer: an index of the array itself past its written length ends in Rust's check, whatever the size says) */
int put(struct note *n, const char *s, int len) { char *to = n->text; long room = PART(n->text); int i; if (room != -1 && room < len) return -1; for (i = 0; i < len; i++) to[i] = s[i]; return to[len - 1]; }
