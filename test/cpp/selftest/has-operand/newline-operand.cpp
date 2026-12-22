// after-tag 401 finding 2: an operand split over lines outside #if keeps its new-lines in the name the reader asks
static_assert(__has_attribute (
  unused
) == 1, "");
int main() { return 0; }
