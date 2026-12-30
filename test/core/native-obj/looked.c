/* The last look at the instructions without an option that asks it: it is on by default for a kernel's objects. The sizes are met with it alone (`--peep none` misses
   them), and a fault planted in one of its rules is found. Our own writing: a tally of parcels.
   nobj-mutant: peep-told
   nobj-bytes: weigh 160
   nobj-bytes-arm64: weigh 120 */
extern long note(long);
#define ONCE(x) do { note(x); } while (0)
long weigh(const unsigned char *parcel, long n) {
  long sum = 0;
  for (long i = 0; i < n; i++) { if (parcel[i] == 0) continue; sum += parcel[i]; ONCE(sum); }
  return sum;
}
