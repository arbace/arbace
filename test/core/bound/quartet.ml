(* CR8 between managed worlds (doc/core/SPEC.md §36.16): the OCaml side of the program quartet. It is typed by the native typer
   against duo-stdlib/stdlib.mli (no unit of OCaml's library), its Lambda quartet.ae, lowered by CR11 (arbace.kernel.ocaml) into
   quartet.core. Each ml_ function is registered by its name, as Callback.register does. scm_show and py_square are its imports. *)

external register : string -> 'a -> unit = "caml_register_named_value"
external magic : 'a -> 'b = "%identity"
external length : string -> int = "%string_length"
external create : int -> bytes = "caml_create_bytes"
external blit : string -> int -> bytes -> int -> int -> unit = "caml_blit_string" [@@noalloc]
external to_string : bytes -> string = "%bytes_to_string"
let ( ^ ) a b =
  let r = create (length a + length b) in
  blit a 0 r 0 (length a); blit b 0 r (length a) (length b); to_string r
external ( lsl ) : int -> int -> int = "%lslint"
external float_of_int : int -> float = "%floatofint"
external ( /. ) : float -> float -> float = "%divfloat"
external ( +. ) : float -> float -> float = "%addfloat"
external not : bool -> bool = "%boolnot"
external exit : int -> 'a = "caml_sys_exit"

(* the imports *)
external scm_show : string -> unit = "scm_show"
external py_square : int -> int = "py_square"

(* another world's error in OCaml: its world, its text, the error itself (§36.5) *)
type foreign
exception Foreign of string * string * foreign
let () = register "arbace.foreign" (Foreign ("", "", magic 0))

(* values: text, numbers, bytes, lists *)
let rec join sep = function [] -> "" | [x] -> x | x :: r -> x ^ sep ^ join sep r
let () = register "ml_join" join
let () = register "ml_succ" (fun (n : int) -> n + 1)
let () = register "ml_big" (fun () -> 1 lsl 60)
let () = register "ml_half" (fun (n : int) -> float_of_int n /. 2.)
let () = register "ml_twice" (fun (x : float) -> x +. x)
let () = register "ml_not" (fun b -> not b)
let () = register "ml_echo" (fun (s : string) -> s)
let () = register "ml_twice_bytes" (fun (b : string) -> b ^ b)
let rec sum = function [] -> 0 | x :: r -> x + sum r
let () = register "ml_sum" sum
let rec sum2 = function [] -> 0 | x :: r -> sum x + sum2 r
let () = register "ml_sum2" sum2

(* functions both ways *)
let rec map f = function [] -> [] | x :: r -> let y = f x in y :: map f r
let () = register "ml_map" (fun (f : int -> int) (l : int list) -> map f l)
let rec each f = function [] -> () | x :: r -> f x; each f r
let () = register "ml_each" (fun (f : int -> unit) (l : int list) -> each f l)
let () = register "ml_adder" (fun n x -> n + x)
let () = register "ml_same" (fun (f : int -> int) -> f)
let () = register "ml_apply" (fun (f : int -> int) x -> f x)
let () = register "ml_call_py" (fun n -> py_square n + 1)

(* errors: OCaml's out, another world's caught; every one; OCaml's end of the program *)
let () = register "ml_div" (fun (a : int) (b : int) -> a / b)
let () = register "ml_guard" (fun (f : int -> int) x ->
  try f x with Foreign (w, m, _) -> scm_show ("ocaml caught " ^ w ^ "'s: " ^ m); -1)
let () = register "ml_any" (fun (f : int -> int) x -> try f x with _ -> -1)
let () = register "ml_exit" (fun (n : int) -> (exit n : int))

(* a resource of OCaml's, handed to Python as an own handle; one that holds a closure, for the cycle through a handle (§36.4) *)
type box = { mutable n : int }
let () = register "ml_box" (fun n -> { n })
let () = register "ml_unbox" (fun b -> b.n)
let () = register "ml_box_free" (fun b -> scm_show "box freed"; b.n <- -1)
type holder = { f : int -> int }
let () = register "ml_hold" (fun f -> { f })
let () = register "ml_held" (fun h x -> h.f x)

(* the interface types of cr8-types (§36.19) for Python's column (§36.20, CR8-T12 to CR8-T18): trio's probes, OCaml's calls of
   Python's, and a list of boxes *)
external ( mod ) : int -> int -> int = "%modint"
let () = register "ml_u64_succ" (fun (n : int) -> n + 1)
let () = register "ml_f32_half" (fun (x : float) -> x /. 2.)
let () = register "ml_char_succ" (fun (c : int) -> c + 1)
type ('a, 'b) result = Ok of 'a | Error of 'b
type color = Red | Green | Blue
let () = register "ml_opt_succ" (fun (o : int option) -> match o with None -> None | Some n -> Some (n + 1))
let () = register "ml_res_flip" (fun (r : (int, string) result) -> match r with Ok n -> Error n | Error s -> Ok s)
let () = register "ml_color_next" (fun c -> match c with Red -> Green | Green -> Blue | Blue -> Red)
type point = { x : int; label : string }
let () = register "ml_point_move" (fun (p : point) -> { x = p.x + 1; label = p.label ^ "'" })
type person = { name : string; nick : string option }
let () = register "ml_greet" (fun (p : person) -> match p.nick with None -> p.name | Some n -> n)
let () = register "ml_divmod" (fun (a : int) (b : int) -> (a / b, a mod b))
let () = register "ml_num_str" (fun (n : int) -> (n + 1, "o"))
external py_u64_succ : int -> int = "py_u64_succ"
external py_f32_half : float -> float = "py_f32_half"
external py_char_up : int -> int = "py_char_up"
external py_opt_succ : int option -> int option = "py_opt_succ"
external py_res_flip : (int, string) result -> (string, int) result = "py_res_flip"
external py_color_next : color -> color = "py_color_next"
external py_point_move : point -> point = "py_point_move"
external py_divmod : int -> int -> int * int = "py_divmod"
let () = register "ml_rows_py" (fun () ->
  (py_u64_succ 41, py_f32_half 3., py_char_up 97, py_opt_succ (Some 1), py_opt_succ None, py_res_flip (Ok 2),
   py_color_next Red, py_point_move { x = 1; label = "o" }, py_divmod 7 2))
let rec boxes k c = if k = c + 1 then [] else { n = k } :: boxes (k + 1) c
let () = register "ml_boxes" (fun (c : int) -> boxes 1 c)
let rec boxes_sum l = match l with [] -> 0 | b :: r -> b.n + boxes_sum r
let () = register "ml_boxes_sum" boxes_sum
