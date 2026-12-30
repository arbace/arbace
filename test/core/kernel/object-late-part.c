// Fixture of c2r's objects: a member's address handed to a static function that isn't always_inline: gcc asks after it has forgotten the member,
// and has all that is left of a named object, or of a block where the address was moved by a number. A block's member handed as it stands
// keeps its own bytes, and so does what an always_inline function asks. SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: os-late */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))

struct desk { char lid[6]; char drawer[14]; int legs; char shelf[8]; };

void *built(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void opened(const char *what, const char *from, long part, long all);
void dusted(void *what);
void spilled(const char *what, int things);

static inline void looked_into(const char *what, const char *from)
{
	int things = 0;

	for (int i = 0; i < 4; i++)
		things += from[i] == 'd';
	if (things < 4)
		spilled(what, things);
	opened(what, from, PART(from), ALL(from));
}

static inline __attribute__((__always_inline__)) long only_part(const char *from)
{
	return PART(from);
}

/* two members of a named object, by two calls */
void desk_own(void)
{
	struct desk d, *o = &d;

	dusted(o);
	looked_into("own lid", o->lid);
	looked_into("own drawer", o->drawer);
	opened("own drawer, inline", o->drawer, only_part(o->drawer), ALL(o->drawer));
}

static inline void drawer_seen(const char *what, const char *from)
{
	int things = 0;

	for (int i = 0; i < 4; i++)
		things += from[i] == 'd';
	if (things < 4)
		spilled(what, things);
	opened(what, from, PART(from), ALL(from));
}

/* a block's member moved on by one */
void desk_built(unsigned long bytes)
{
	struct desk *d = built(bytes);

	dusted(d);
	drawer_seen("built lid + 1", d->lid + 1);
	drawer_seen("built drawer + 1", d->drawer + 1);
}

static inline void shelf_seen(const char *what, const char *from)
{
	int things = 0;

	for (int i = 0; i < 4; i++)
		things += from[i] == 'd';
	if (things < 4)
		spilled(what, things);
	opened(what, from, PART(from), ALL(from));
}

/* a block's member as it stands */
void desk_plain(unsigned long bytes)
{
	struct desk *d = built(bytes);

	dusted(d);
	shelf_seen("built drawer", d->drawer);
	shelf_seen("built lid", d->lid);
	opened("built drawer + 1, inline", d->drawer, only_part(d->drawer + 1), ALL(d->drawer));
}
