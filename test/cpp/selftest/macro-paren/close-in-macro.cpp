// review 495's F2 through after-tag 443: the operand's closing parenthesis from a macro's expansion, the rest of it (`+ (2`) left
// in the stream as libcpp leaves it: 1 + (2), the parenthesised 2 the wrap's value
#define CL unused) + (2
int a = __has_attribute(CL);
