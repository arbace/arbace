double roundeven (double);
float roundevenf (float);
long double roundevenl (long double);
int main (void) { return (int) roundeven (3.5) + (int) roundevenf (2.5f) * 10 + (int) roundevenl (-2.5L) * 100 + 400; }
