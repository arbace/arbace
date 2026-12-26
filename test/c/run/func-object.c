/* ci-run verdict: exit 0. __func__ is an object of its own in each function, as if declared `static const char __func__[] = "name";` at its brace
   (6.4.3.1): no string literal's array is it, though its bytes are the same, nor another function's __func__; gcc's __FUNCTION__ and
   __PRETTY_FUNCTION__ are another object each. ci gave them all the literal's array. Checks itself; gcc 16.2 says the same at -O0 to -O3. */
#include <stdio.h>
#include <string.h>

static int bad;
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }

static const char *name(void) { return __func__; }
static const char *held(void) { static const char *const at = __func__; return at == __func__ ? at : 0; }
static int is_mine(const char *s) { return s == __func__; }

int main(void)
{
	const char *f = __func__, *g = __FUNCTION__, *p = __PRETTY_FUNCTION__;
	want("one a function", f == __func__, 1);
	want("__FUNCTION__, one a function", g == __FUNCTION__, 1);
	want("__func__ and __FUNCTION__", f == g, 0);
	want("__func__ and __PRETTY_FUNCTION__", f == p, 0);
	want("__FUNCTION__ and __PRETTY_FUNCTION__", g == p, 0);
	want("__func__ and a literal", f == "main", 0);
	want("__FUNCTION__ and a literal", g == "main", 0);
	want("each call's", name() == name(), 1);
	want("a static's initializer", held() != 0, 1);
	want("a caller's equal literal", is_mine("is_mine"), 0);
	want("the names", strcmp(f, "main") | strcmp(g, "main") | strcmp(p, "main") | strcmp(name(), "name") | strcmp(held(), "held"), 0);
	want("the size", (int)(sizeof __func__ + sizeof __FUNCTION__), 10);
	want("the elements const", _Generic(&__func__[0], const char *: 1, char *: 2), 1);
	want("and __FUNCTION__'s", _Generic(&__FUNCTION__[0], const char *: 1, char *: 2), 1);
	return bad;
}
