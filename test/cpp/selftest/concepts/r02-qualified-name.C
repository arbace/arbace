// n-cpp-concepts R2: an atomic constraint naming T::x of a complete class without x is not satisfied ([temp.constr.atomic]/3);
// the failed substitution is GCC's explanation, an error at the atom (cpp-tpl2; gcc's own record: cpp2a/concepts-access2.C line 4)
template<typename T> concept HasDefault = T::is_pettable; // { dg-error "is not a member" }
struct lizard { };
struct dog { static constexpr bool is_pettable = true; };
template<HasDefault T> void pet(T);
int main() {
  pet(lizard{}); // { dg-error "no matching" }
  pet(dog{});
}
