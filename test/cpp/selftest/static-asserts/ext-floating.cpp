// small-runtime-1230: [conv.rank]/2's subranks. Of two floating types of one format, the usual arithmetic conversions ([expr.arith.conv]/1)
// take the greater subrank, whichever side it stands on, and overload resolution ([over.ics.rank]/4) prefers it: a standard type's is
// the least. The checker had read every subrank as 0 and taken the left operand's type. (g++ 15.2 accepts it.)
template <class T, class U> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
constexpr int f(double) { return 0; }
constexpr int f(_Float32x) { return 1; }

static_assert(same<decltype(1.0f + 1.0f32), _Float32>);
static_assert(same<decltype(1.0f32 + 1.0f), _Float32>);
static_assert(same<decltype(1.0 * 1.0f64), _Float64>);
static_assert(same<decltype(1.0f64 * 1.0), _Float64>);
static_assert(same<decltype(1.0f32x - 1.0f64), _Float64>);
static_assert(same<decltype(true ? 1.0L : 1.0f64x), _Float64x>);
static_assert(same<decltype(1.0f + 1.0f64), _Float64>);
static_assert(same<decltype(1.0f32 + 1.0), double>);
static_assert(f(1.0f64) == 1);
