# py-own-1222 (doc/core/SPEC.md §31.8): python_run_ir.ir is this program's module written by hand, for the two instructions no module
# compiled whole holds: print-expr (an interactive statement's, arbace.python.compile's mode :single) and exit-init-check (a class
# call's check of its __init__'s value, which pyi's calls make themselves). bin/core-kernel python-run-sample runs it as it runs
# python_run_own.py: "shown" printed through sys.displayhook, None taken by the check, then 5 refused, the TypeError the run's end.
"shown"
None
5
