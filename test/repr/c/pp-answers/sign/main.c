/* The line a log's call is at, when the log is taken away among its arguments: the call's own, for every __LINE__ in them; taken away and
   given back, each its own line. A call that another macro's text begins is judged by the name in the text. */
#define LOG(line, text) log(line, text)
#define NOTE(x) x
#define FIRST(x) x LOG
LOG(
#undef LOG
  __LINE__,
  NOTE(__LINE__)
);
#define LOG(line, text) log(line, text)
LOG(__LINE__,
#undef LOG
#define LOG(line, text) log(text, line)
  __LINE__
);
NOTE(
  __LINE__
#undef NOTE
  LOG(__LINE__,
    __LINE__)
);
FIRST(0;)
  (__LINE__,
#undef LOG
  __LINE__);
#define LOG(line, text) log(line, text)
FIRST(1;)
  (__LINE__,
#undef FIRST
  __LINE__);
int end = __LINE__;
