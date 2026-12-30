/* the name __FILE__ gives in a header: the directory and the header's name as they are written (doc/c/SPEC.md §9.1; Arbace's own, EPL-1.0) */
#define WHERE __FILE__
#define DIR names/
#define STR_(x) #x
#define STR(x) STR_(x)
char *main0 = WHERE;
#include STR(DIR/one.h)
#include <names/../names/one.h>
#include "beside.h"
#include "./beside.h"
#include "../src/beside.h"
#include <system.h>
char *main1 = WHERE;
