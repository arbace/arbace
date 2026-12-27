// std: gnu++20
// Not a program: its imports need the modules built, and clang rejects the one in the linkage specification. Read and printed only.
import one;
extern "C" { import two; }
extern "C" {
import four;
}
export { import three; }
int main() { return 0; }
// args: -fmodules-ts
