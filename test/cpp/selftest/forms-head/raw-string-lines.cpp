// std: gnu++20
// queue 872: lines of a raw string that look like directives are the string's: unbalanced, balanced, in a macro's argument, in a kept text,
// beside a directive in the same declaration
// text: {:designator 1, :directive 1}
const char *a = R"(
#define NOT 1
#if 0
)";
const char *b = R"glsl(#version 300
#ifdef GL_ES
precision highp float;
#endif
void main() {}
)glsl";
#define ID(x) x
const char *c = ID(R"(
#endif
)");
const char *d[] = {[0] = R"-(
#else
)-" "'\"", [1] = "/*"};
const char *e =
#define TAIL "t"
    R"(
#undef TAIL
)" TAIL;
int f(char q = '"', int n = 1'000, const char *s = R"(
#if 1
)") { return s[1] - '#' + n - 1000 + q - '"'; }
int size(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}
int main()
{
    const char *v = R"x(
#else
)x";
    const char *w = R"(
#if 1
#endif
)";
    return (size(a) != 21) + (size(b) != 71) + (size(c) != 8) + (size(d[0]) != 9) + (size(d[1]) != 2) + (size(e) != 14) + f() + (size(v) != 7) + (size(w) != 14) + (sizeof(R"(
#pragma x
#endif
)") != 19);
}
