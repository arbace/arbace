type ('a, 'b) t = T of 'a constraint 'a = 'b list constraint 'b = int
let f (T x : (string list, 'b) t) = x
