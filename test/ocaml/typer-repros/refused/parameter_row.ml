type 'a t = 'a constraint 'a = [> `A of int]
let f (x : [ `A of string ] t) = x
