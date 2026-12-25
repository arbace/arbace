// cpp-goto-1224: a goto past a class variable, [stmt.dcl]/3: s was destroyed, never constructed
struct S { S(); ~S(); }; int main() { goto L; S s; L: return 0; }
