/* Beside object-sites-lettered.c. */
int printf(const char *, ...);
static char box[40];
void *shelf(int k) { printf("shelf %d\n", k); return box + k; }
int stamp(int sack, int letter) { printf("stamp %d %c\n", sack, letter); return 3; }
int weigh_out(int sack, const char *town) { printf("weigh %d %s\n", sack, town); return 7; }
int by_letter(int sack, int letter) { printf("fee %d %c\n", sack, letter); return letter % 11; }
int by_name(int sack, const char *town) { return by_letter(sack, *town); }
int riga(int), abroad(int, const char *), valga(int, const char *), third(int);
int main(void) { printf("%d\n", riga(4)); printf("%d\n", abroad(5, "Oslo")); printf("%d\n", valga(6, "Turku")); printf("%d %d\n", third(3), third(2)); return 0; }
