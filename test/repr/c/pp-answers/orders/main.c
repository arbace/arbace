/* A kitchen's orders: what the cook was told last by name stands, whatever the house's rules say after it. Each -D and -U in opts stands before
   the option that defines or drops the macro, and gcc takes it after them all. */
#ifdef __OPTIMIZE__
int hurried = __OPTIMIZE__;
#else
int unhurried;
#endif
#ifdef __NO_INLINE__
int apart = __NO_INLINE__;
#endif
#ifdef __CHAR_UNSIGNED__
int plain = __CHAR_UNSIGNED__;
#else
int salted;
#endif
#ifdef __GNUC_STDC_INLINE__
int modern = __GNUC_STDC_INLINE__;
#endif
int course = COURSE, hosted = __STDC_HOSTED__;
