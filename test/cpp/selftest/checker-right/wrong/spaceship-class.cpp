namespace std { struct strong_ordering { int v; static const strong_ordering less, equal, greater; }; } struct M { int m; }; struct S { M m; std::strong_ordering operator<=>(const S &) const = default; }; int main() { S a, b; a <=> b; }
// error: no match for 'operator<=>'
