int main(void) {
#ifdef true
  return 1;
#endif
#ifdef false
  return 2;
#endif
#ifdef nullptr
  return 3;
#endif
#if defined true || defined nullptr
  return 4;
#endif
  return 0; }
