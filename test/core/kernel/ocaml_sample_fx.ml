(* CR11's OCaml round trip, the effects sample: a unit that performs an effect is refused (class effects) until queue 704's
   measurement rules on the one-shot route (doc/core/SPEC.md §23). *)
open Effect
open Effect.Deep
type _ Effect.t += Ask : int Effect.t
let () =
  print_int (match_with (fun () -> perform Ask + 1) () { retc = Fun.id; exnc = raise;
    effc = fun (type a) (e : a Effect.t) -> match e with Ask -> Some (fun (k : (a, _) continuation) -> continue k 41) | _ -> None })
