#!/bin/bash
# The mutants of steps-test (its part 8), the second, the fourth and so on: each rule of `bin/gate --steps` taken out of a copy of bin/gate,
# the runner or the planner, and the control that holds it must fail there. The others, and why they are apart: steps-mutants-test.
# needs: exe (the planner on stage 0)
# gate-tests: first (with steps-test the longest by far)
set -u
exec env STEPS_TEST_ONLY=mutants STEPS_TEST_HALF=2 "${0%/*}/steps-test.bash"
