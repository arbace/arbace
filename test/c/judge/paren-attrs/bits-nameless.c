/* queue 873: a nameless bit-field's attributes before its colon */
struct s { int __attribute__((unused)) : 3; __attribute__((unused)) int : 4; int a : 2; };
int main(void) { return sizeof(struct s) != 4; }
