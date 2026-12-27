#!/bin/bash
# The mutants of steps-test (its part 8), the first, the third and so on: each rule of `bin/gate --steps` taken out of a copy of bin/gate,
# the runner or the planner, and the control that holds it must fail there. The others: steps-mutants-2-test. Tests of their own since
# gate-tests2-1227: beside steps-test's cases, not after them, they no longer hold a whole run of the gate's tests up.
# needs: exe (the planner on stage 0)
# gate-tests: first (with steps-test the longest by far)
set -u
exec env STEPS_TEST_ONLY=mutants STEPS_TEST_HALF=1 "${0%/*}/steps-test.bash"
