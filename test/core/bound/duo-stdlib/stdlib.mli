(* The interface duo.ml is typed against (doc/core/SPEC.md §36.9): the predefined operators it uses, each a primitive of the
   compiler's, so its unit names no unit of OCaml's library and the program needs none. Not OCaml's stdlib.mli: written here. *)
external ( + ) : int -> int -> int = "%addint"
external ( - ) : int -> int -> int = "%subint"
external ( * ) : int -> int -> int = "%mulint"
external ( / ) : int -> int -> int = "%divint"
external ( = ) : 'a -> 'a -> bool = "%equal"
external ( == ) : 'a -> 'a -> bool = "%eq"
external raise : exn -> 'a = "%raise"
type 'a ref = { mutable contents : 'a }
external ref : 'a -> 'a ref = "%makemutable"
external ( ! ) : 'a ref -> 'a = "%field0"
external ( := ) : 'a ref -> 'a -> unit = "%setfield0"
