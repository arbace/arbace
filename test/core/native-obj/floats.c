/* Our own writing (knative-1226): floating values in initializers, the functions without a floating register.
 * nobj-mutant: float-cut
 */
static double one = 4195835.0, third = -(1.0 / 3);
static float half = -1.5f;
double row[3] = { 0.1, 2 }; float mixed[4] = { 7, 0.1, -3, 16777217 };
struct both { char c; float f; double d; } both = { 'b', 1e10f, -0.0 };
const double *one_of(int i) { return i ? i == 1 ? &one : &third : row; }
const float *half_of(int i) { return i ? mixed + i - 1 : &half; }
