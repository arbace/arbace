/* The unit whose code tells whether rustc puts a header's functions in early (wagon.h). Each function below calls one of them twice, the first time on a way that ends in wagon_stop: LLVM takes that way
   for a rare one and leaves a call there, where rustc's MIR inliner, which doesn't ask how often a way is gone, puts the body in. The names say the shape: porter_div_.., porter_out_... Arbace's own, EPL-1.0. */
#include "wagon.h"
int porter_div_each(const struct wagon *w, int hands)
{
	if (hands > w->axle) { wagon_note(w, wagon_each(w, hands)); wagon_stop(w); }
	return wagon_each(w, hands + 1);
}
int porter_div_share(const struct wagon *w, int hands)
{
	if (hands > w->axle) { wagon_note(w, wagon_share(w, hands)); wagon_stop(w); }
	return wagon_share(w, hands + 1);
}
int porter_out_hitch(struct wagon *w, int by)
{
	if (w->wear > 90) { wagon_note(w, wagon_hitch(w, by)); wagon_stop(w); }
	return wagon_hitch(w, by + 1);
}
int porter_out_tip(struct wagon *w, int by)
{
	if (w->wear > 90) { wagon_note(w, wagon_tip(w, by)); wagon_stop(w); }
	return wagon_tip(w, by + 1);
}
