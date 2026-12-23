(* the class's parameter is each object's own, though its variable's type is an abbreviation without constraint: o#all is an int list *)
type 'a st = < push : 'a -> unit; all : 'a list >
class ['a] s = object val mutable l : 'a list = [] method push x = l <- x :: l method all = l end
class ['a] c = object val v : 'a st = new s method add x = v#push x method all = v#all end
let f () = let o = new c in o#add 1; o#all
let () = print_string (List.hd (f ()))
