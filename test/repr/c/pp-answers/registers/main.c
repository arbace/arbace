/* The names of a chip's registers, made of a unit's, a bank's and a field's. The first chips have one bank, whose name is nothing: the blank
   it leaves before a field is no part of the name that ## makes. */
#define BANK
#define REGISTER(unit, ...) unit ## __VA_OPT__(__VA_ARGS__) ## _reg
#define FIELD(unit, ...) unit __VA_OPT__(. __VA_ARGS__) = 0
#define SPELL(...) #__VA_ARGS__
#define SPELL_ALL(...) SPELL(__VA_ARGS__)
extern volatile unsigned REGISTER(timer), REGISTER(timer, BANK _count), REGISTER(serial, BANK _control);
const char *names[] = { SPELL_ALL([REGISTER(timer, BANK _count)]), SPELL_ALL([FIELD(serial, BANK speed)]), SPELL_ALL([FIELD(serial)]) };
