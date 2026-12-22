int main (void) { return (int) __builtin_roundeven (3.5) + (int) __builtin_roundevenf (2.5f) * 10 + (int) __builtin_roundevenl (-2.5L) * 100 + (int) __builtin_roundeven (7); }
