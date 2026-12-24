// cpp-explicit-inst-1224: a thread-local one's destructor had been lost; refused by name
extern "C" int printf(const char*,...);struct F{int k;~F(){printf("~F%d ",k);}};F&t(){thread_local F f;return f;}int main(){t().k=1;printf("main\n");}
