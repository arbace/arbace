(* CR11's OCaml evaluator, the effects program (doc/core/SPEC.md §23.9; bin/core-kernel ocaml-run-sample): OCaml 5's effects on
   the core's evaluator over oi's machine (CR11-O24 (a): runstack, perform, resume, reperform and the fibers' externals oi's
   primitives), each of Effect's ways once: a deep handler resumed in tail position 200,000 times (a tail call, or the stack
   grows), a generator, a shallow handler, discontinue, reperform through a handler that does not match, an unhandled effect, a
   continuation resumed twice, an exception out of a fiber, and a scheduler of cooperative threads. *)
open Effect
open Effect.Deep

type _ Effect.t += Ask : int Effect.t | Tick : unit Effect.t | Yield : unit Effect.t | Fork : (unit -> unit) -> unit Effect.t
type _ Effect.t += Gen : int -> unit Effect.t | Other : unit Effect.t

let count n =
  let s = ref 0 in
  try_with (fun () -> for _ = 1 to n do perform Tick done; !s) ()
    { effc = fun (type a) (e : a Effect.t) -> match e with
        | Tick -> Some (fun (k : (a, _) continuation) -> incr s; continue k ())
        | _ -> None }

let ask_sum () =
  match_with (fun () -> perform Ask + perform Ask * 2) ()
    { retc = (fun v -> v + 1000); exnc = raise;
      effc = fun (type a) (e : a Effect.t) -> match e with Ask -> Some (fun (k : (a, _) continuation) -> continue k 7) | _ -> None }

let gen_list n =
  let acc = ref [] in
  match_with (fun () -> for i = 1 to n do perform (Gen i) done) ()
    { retc = (fun () -> List.rev !acc); exnc = raise;
      effc = fun (type a) (e : a Effect.t) -> match e with
        | Gen i -> Some (fun (k : (a, _) continuation) -> acc := i * i :: !acc; continue k ())
        | _ -> None }

let shallow () =
  let open Effect.Shallow in
  let rec go (k : (unit, int) continuation) n =
    continue_with k () { retc = (fun v -> v + n); exnc = raise;
      effc = fun (type a) (e : a Effect.t) -> match e with
        | Tick -> Some (fun (k' : (a, _) continuation) -> go k' (n + 1))
        | _ -> None }
  in
  go (fiber (fun () -> perform Tick; perform Tick; perform Tick; 100)) 0

exception Stop of int

let discontinued () =
  try_with (fun () -> try perform Ask with Stop n -> n * 3) ()
    { effc = fun (type a) (e : a Effect.t) -> match e with
        | Ask -> Some (fun (k : (a, _) continuation) -> discontinue k (Stop 14))
        | _ -> None }

let reperformed () =
  try_with (fun () ->
      try_with (fun () -> perform Ask + 1) ()
        { effc = fun (type a) (e : a Effect.t) -> match e with Tick -> Some (fun (k : (a, _) continuation) -> continue k ()) | _ -> None })
    ()
    { effc = fun (type a) (e : a Effect.t) -> match e with Ask -> Some (fun (k : (a, _) continuation) -> continue k 99) | _ -> None }

let unhandled () = try perform Other; "handled" with Effect.Unhandled Other -> "unhandled Other"

let twice () =
  let saved = ref None in
  let r = try_with (fun () -> perform Ask) ()
      { effc = fun (type a) (e : a Effect.t) -> match e with
          | Ask -> Some (fun (k : (a, _) continuation) -> saved := Some (Obj.magic k); continue k 5)
          | _ -> None } in
  match !saved with
  | Some k -> (try ignore (continue (k : (int, int) continuation) 6); "resumed twice" with Effect.Continuation_already_resumed -> Printf.sprintf "%d then already resumed" r)
  | None -> "no continuation"

let escapes () =
  match match_with (fun () -> failwith "inside") () { retc = (fun () -> "returned"); exnc = (fun e -> "exnc " ^ Printexc.to_string e);
                                                     effc = fun (type a) (_ : a Effect.t) -> None } with
  | s -> s

let scheduler () =
  let q = Queue.create () and log = Buffer.create 64 in
  let rec spawn f =
    match_with f () { retc = (fun () -> next ()); exnc = raise;
      effc = fun (type a) (e : a Effect.t) -> match e with
        | Yield -> Some (fun (k : (a, _) continuation) -> Queue.push (fun () -> continue k ()) q; next ())
        | Fork g -> Some (fun (k : (a, _) continuation) -> Queue.push (fun () -> continue k ()) q; spawn g)
        | _ -> None }
  and next () = if Queue.is_empty q then () else (Queue.pop q) () in
  let worker name n () = for i = 1 to n do Buffer.add_string log (Printf.sprintf "%s%d " name i); perform Yield done in
  spawn (fun () -> perform (Fork (worker "a" 3)); perform (Fork (worker "b" 2)); worker "m" 2 ());
  Buffer.contents log

let () =
  Printf.printf "count %d\n" (count 200_000);
  Printf.printf "ask %d\n" (ask_sum ());
  Printf.printf "gen %s\n" (String.concat "," (List.map string_of_int (gen_list 6)));
  Printf.printf "shallow %d\n" (shallow ());
  Printf.printf "discontinue %d\n" (discontinued ());
  Printf.printf "reperform %d\n" (reperformed ());
  Printf.printf "%s\n" (unhandled ());
  Printf.printf "%s\n" (twice ());
  Printf.printf "%s\n" (escapes ());
  Printf.printf "sched %s\n" (scheduler ())
