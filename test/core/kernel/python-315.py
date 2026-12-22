# attach check's 3.15-only sample (queue 786's review, M2): read under 3.15.2's grammar (:minor 15) it is forms, under
# 3.14.10's (the default) ast.parse's SyntaxError, an error form: the two rows differ in kind, so :minor is seen crossing the pipe.
lazy import json
x = [*a for a in b]
