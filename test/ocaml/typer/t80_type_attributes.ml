(* ocaml-ordinary-1225: a type declaration's [@@unboxed], [@@immediate] and [@@immediate64] in the signature (Oprint.print_out_type_decl);
   no value of the unboxed record is made, a block here (doc/ocaml/TYPER.md, its named limits), so that the Lambda is ocamlc's *)
type id = Id of int [@@unboxed]
type wrap = { it : string } [@@unboxed]
type 'a any = Any : 'b * ('b -> 'a) -> 'a any
type pack = Pack : 'a list -> pack [@@unboxed]
type color = Red | Green [@@immediate]
type both = B of int [@@unboxed] [@@immediate]
module M : sig
  type t [@@immediate]
  type u [@@immediate64]
  type v = private V of string [@@unboxed]
  val mk : int -> t
  val v : string -> v
end = struct
  type t = int
  type u = int
  type v = V of string [@@unboxed]
  let mk x = x
  let v s = V s
end
let () =
  let (Id n) = Id 3 in
  let (Pack l) = Pack [ 1; 2 ] in
  let (M.V s) = M.v "v" in
  ignore (M.mk 1);
  Printf.printf "%d %d %s %b\n" n (List.length l) s (Red = Green);
  match B 4, Any (3, string_of_int) with B b, Any (x, f) -> Printf.printf "%d %s\n" b (f x)
