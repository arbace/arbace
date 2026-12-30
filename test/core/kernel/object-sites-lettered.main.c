/* Beside object-sites-lettered.c. */
typedef unsigned long size;
int printf(const char *, ...);
static char box[40];
void *shelf(int k) { return box + k; }
int stamp(int sack, int letter) { printf("stamp %d %c\n", sack, letter); return 3; }
int weigh_out(int sack, const char *town) { printf("weigh %d %s\n", sack, town); return 7; }
int by_letter(int sack, int letter) { printf("fee %d %c\n", sack, letter); return letter % 11; }
int by_name(int sack, const char *town) { return by_letter(sack, *town); }
int sealed_by(void *b, size n) { printf("sealed %d %lu\n", (int)((char *)b - box), n); return 1; }
int riga(int), abroad(int, const char *), valga(int, const char *), third(int);
int main(void) { printf("%d\n", riga(4)); printf("%d\n", abroad(5, "Oslo")); printf("%d\n", valga(6, "Turku")); printf("%d\n", third(3)); return 0; }
