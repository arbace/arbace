// cpp-dead-case-1224 (main's u04): the taken case is an if whose two branches both end in break, so no execution reaches the
// default. g++ 15.2 takes it and prints 4. clang++ 23 refuses it, by our reading because its CodeGenFunction::CollectStatementsForCase
// (EmitSwitchStmt's constant case) gives up at a break nested in an if and writes the whole body. Chosen by the standard, as g++
// does: [stmt.if] runs one branch, [stmt.break] leaves the switch from either, so by [stmt.switch] no execution enters the default.
// GCC's manual defines the error attribute as an error "if the call is not eliminated through dead code elimination", and this call
// is one no execution makes. clang's refusal is a limit of how far it folds, not a rule of the language. Refused at c7237d8fff.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; switch (1) { case 1: if (nn) { x = 4; break; } else break; default: er(2); } printf("%d\n", x); }
