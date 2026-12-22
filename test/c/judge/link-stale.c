/* queue 852 (after-tag 132): a program whose recorded refusal goes stale. Built under a check's id, as it is, C's link refuses
   it (:link-unresolved: link_error, which nothing defines); with -DLINK_STALE_DEFINED it defines link_error, links and exits
   0, so a record that keeps the refusal is stale. With -I- the read refuses it (:read-refused, option), whatever it defines. */
void link_error (void);

#ifdef LINK_STALE_DEFINED
void link_error (void) { }
#endif

int main (void)
{
  link_error ();
  return 0;
}
