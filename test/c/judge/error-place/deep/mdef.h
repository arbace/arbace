/* macros alone: no error names this file (the forms' lines are a macro's invocation, SPEC 10.3) */
#define DECL(n) int n = undeclared_in_decl;
#define WHOLE \
  int whole = undeclared_in_whole;
#define BODY return undeclared_in_body;
