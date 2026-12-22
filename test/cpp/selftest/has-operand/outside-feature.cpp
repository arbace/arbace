// review 495's question 3: libcpp answers __has_feature and __has_extension on every line, as the other operators (gcc-15.2.0's
// libcpp/init.cc:469-470, macro.cc:766-769), so also when an operand's expansion gives one: its number is no name ("requires an
// identifier"); the reader once left them as text outside a directive and inside an operand
int q = __has_feature(cxx_rtti);
#define H __has_feature(cxx_rtti)
int n = __has_attribute(H);
