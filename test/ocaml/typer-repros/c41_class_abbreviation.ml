(* a class whose instance variable's type is an abbreviation of its parameter, an object at int and one at string *)
type 'a st = < push : 'a -> unit; all : 'a list >
class ['a] s = object val mutable l : 'a list = [] method push x = l <- x :: l method all = l end
class ['a] c = object val v : 'a st = new s method add x = v#push x method all = v#all end
let f () = let o = new c in o#add 1; o#all
let g () = let o = new c in o#add "a"; o#all
let () = print_int (List.hd (f ())); print_string (List.hd (g ()))
