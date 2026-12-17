# The host's memory as the gate and the big lock size it: ONE number, the floor (the user's ruling of 2026-12-15;
# doc/GATE-SURVEY.md, "As built: the memory floor"). This VM's RAM floor is 56 GiB: the host's auto-balloon governor never
# leaves it less (ram_floor_mib in the VM's helper.json, deployed 2026-12-15 18:04 UTC), and it is the only memory guaranteed.
# The guest's MemTotal and MemAvailable follow the balloon (32 -> 28 -> 38 GiB within an hour on 2026-12-15): a budget or a
# cap sized from them moves under a running step, and the second clean run of GG5 died so (javad-build killed by a cap
# derived from a shrunken MemTotal). Hence every size below comes from the floor, never from /proc/meminfo:
#   mem_floor_gib     the floor: ARBACE_MEM_FLOOR_GIB (another host: the Mac, a test), else 56
#   mem_budget_gib    the gate's memory budget, GATE_MEM_BUDGET_GIB, else the floor less 4 (52): the lanes' budget
#                     (bin/gate-lane), the clean run's, and the planner's refusal of a step declaring more (gate.plan)
#   mem_all_gib       what bin/heavy-lock's HEAVY_MEM_GIB=all stands for (a job that runs alone: the whole gate): the floor
#                     less 2 (54), the cap a whole run is held to (bin/heavy-lock's group of an `all` job, GM-1 (b))
# Live memory is still read where it decides only whether to wait now, never a size: bin/heavy-lock's admission beside
# other holders (MemAvailable less 2 GiB), bin/gate-lane's free mode (MemAvailable less the margin), and the samplers'
# and records' logs. Reads nothing, writes nothing, names no checkout path: sourced by bin/gate, bin/gate-lane and bin/heavy-lock.
mem_floor_default_gib=56
mem_floor_gib() {
  local f=${ARBACE_MEM_FLOOR_GIB:-$mem_floor_default_gib}
  case $f in ''|*[!0-9]*) echo "mem-floor: ARBACE_MEM_FLOOR_GIB=$f: a whole number of GiB" >&2; echo "$mem_floor_default_gib"; return 1 ;; esac
  echo "$(( 10#$f ))"
}
# A floor that is not a whole number fails both below (status 1, nothing printed), whatever GATE_MEM_BUDGET_GIB says: the
# floor still sizes `all` and the record, and a "28G" or "28.5" must not plan against the default (the review of 2026-12-17)
mem_budget_gib() {
  local f b; f=$(mem_floor_gib) || return 1
  if [ -n "${GATE_MEM_BUDGET_GIB:-}" ]; then echo "$GATE_MEM_BUDGET_GIB"; return; fi
  b=$(( f - 4 )); [ "$b" -ge 1 ] || b=1; echo "$b"
}
mem_all_gib() {
  local f a; f=$(mem_floor_gib) || return 1; a=$(( f - 2 )); [ "$a" -ge 1 ] || a=1; echo "$a"
}
