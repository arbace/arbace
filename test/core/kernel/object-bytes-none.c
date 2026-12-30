/* Two operands behind which gcc has no size, or the object's rest, where c2r said the part's own (doc/core/SPEC.md §15.56). `a ?: b` keeps a in a temporary, an effect to
   gcc's size builtins, unless a is a constant or an object's own address; and the row of a table in a structure, `*t->cells`, is to gcc a place behind a pointer,
   whose last array may go on, not the element of an array. Judged with object-bytes-none.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-statement */
/* c2r-mutant: os-indexed */
#define PART(p) ((long)__builtin_object_size(p, 1))
struct cell { char mark[4]; char text[6]; };
struct table { struct cell cells[2][3]; struct cell head[2]; struct cell *spill; int more; };
static struct table here;
struct cell two[2];

void behind(long *a, struct table *t, struct cell *c, int k)
{
	a[0] = PART((t->head ?: t->spill)->mark); a[1] = PART((t->spill ?: t->head)->mark); a[2] = PART((c ?: c)->mark); a[3] = PART(t->head[k ?: 1].mark);
	a[4] = PART((two ?: c)->mark); a[5] = PART((&here.head[1] ?: c)->mark); a[6] = PART(t->head[1 ?: k].mark); a[7] = PART((k ? t->head : t->head)->mark);
	a[8] = PART((*t->cells)->text); a[9] = PART((**t->cells).text); a[10] = PART((*(t->cells + 1))->text); a[11] = PART((*t->cells)[1].text); a[12] = PART(t->cells[0]->text); a[13] = PART((*&t->head)->text);
}
int note(struct table *t, const char *s, int n) { long room = PART((*t->cells)->text); if (room != -1 && room < n) return -1; __builtin_memcpy((*t->cells)->text, s, n); return t->cells[0][1].mark[0]; }
