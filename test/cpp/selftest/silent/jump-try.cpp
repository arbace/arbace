// cpp-goto-1224: into a try block, [except.pre]/2
int main() { goto L; try { L: ; } catch (int) { } return 0; }
