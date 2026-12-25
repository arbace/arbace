package p738.pk;

import p738.PkgOwn;

/* Below PkgOwn's class, which overrides nothing: in Base's package again, so it does override Base's m, not that class's. */
public class Far extends PkgOwn.Other {
  int m() { return 21; }
}
