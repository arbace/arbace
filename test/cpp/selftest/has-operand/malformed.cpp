// review 495's F4: operands that are no name, each gcc's error ("requires an identifier": a string, an empty expansion, an empty
// operand, a number), answered 0 with no lookup; the reader once answered 0 with no word for all but the attribute operators'
#define S "unused"
#define E
int a = __has_attribute(S);
int b = __has_builtin(E);
int c = __has_attribute();
int d = __has_builtin(1+2);
