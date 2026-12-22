#define FN __FUNCTION__
#define PF __PRETTY_FUNCTION__
int main(void) { return sizeof FN + sizeof PF + sizeof __func__ - 15; }
