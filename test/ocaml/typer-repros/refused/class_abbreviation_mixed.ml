(* one object of the class of class_abbreviation.ml, given an int and a string *)
type 'a st = < push : 'a -> unit; all : 'a list >
class ['a] s = object val mutable l : 'a list = [] method push x = l <- x :: l method all = l end
class ['a] c = object val v : 'a st = new s method add x = v#push x method all = v#all end
let () = let o = new c in o#add 1; o#add "a"
