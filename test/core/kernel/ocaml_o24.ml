(* CR11-O24 (b)'s measurement and its judge (doc/core/SPEC.md §23.13; bin/core-kernel ocaml-o24-sample): OCaml 5's effects
   on oi's fibers and on the core's own delimited control, the same programs. With no argument every case runs at the sample's
   size (its output test/core/kernel/ocaml_o24.out, oi's); `CASE N` runs one case at size N (the measurement's runs).
     gen      a generator via effects: an iterator turned into a pull function, each next a resume of the stored continuation
     deep     100 nested handlers, N performs from the innermost each handled by the outermost (99 reperforms a perform)
     shallow  a shallow handler's loop: continue_with a fresh handler at each of N performs
     tight    perform and continue in a tight loop: one deep handler, continue in tail position
     disc     N handlers each entered, performed to and discontinued with an exception the body catches
     twice    N continuations each resumed twice: the second Continuation_already_resumed
     stale    N bodies of two performs: the first continuation resumed again while its fiber waits at the second perform
              (Continuation_already_resumed, the take's own rule), then the second resumed (the review's probe_stale)
     unhandled N effects performed with no handler (Effect.Unhandled), then N through a handler that does not match
     live     N generators each suspended at once, all alive together, then each resumed to its end *)
open Effect
open Effect.Deep

type _ Effect.t += Yield : int -> unit Effect.t | Ask : int Effect.t | Pass : unit Effect.t | Never : unit Effect.t

exception Boom of int

let gen n =
  let iter () = for i = 1 to n do perform (Yield i) done in
  let step = ref (fun () -> None) in
  let start () =
    match_with iter ()
      { retc = (fun () -> step := (fun () -> None); None); exnc = raise;
        effc = fun (type a) (e : a Effect.t) -> match e with
          | Yield v -> Some (fun (k : (a, _) continuation) -> step := (fun () -> continue k ()); Some v)
          | _ -> None } in
  step := start;
  let rec drain s c = match !step () with Some v -> drain (s + v) (c + 1) | None -> (s, c) in
  let s, c = drain 0 0 in
  Printf.sprintf "%d yields, sum %d" c s

let rec nest d f =
  if d = 0 then f ()
  else
    match_with (fun () -> nest (d - 1) f) ()
      { retc = Fun.id; exnc = raise;
        effc = fun (type a) (e : a Effect.t) -> match e with
          | Pass -> Some (fun (k : (a, _) continuation) -> continue k ())
          | _ -> None }

let deep n =
  let body () = let s = ref 0 in for _ = 1 to n do s := !s + perform Ask done; !s in
  let r = try_with (fun () -> nest 99 body) ()
      { effc = fun (type a) (e : a Effect.t) -> match e with
          | Ask -> Some (fun (k : (a, _) continuation) -> continue k 1)
          | _ -> None } in
  Printf.sprintf "%d performs through 100 handlers, sum %d" n r

let shallow n =
  let open Effect.Shallow in
  let count = ref 0 in
  let rec loop (k : (unit, int) continuation) =
    continue_with k ()
      { retc = (fun c -> c); exnc = raise;
        effc = fun (type a) (e : a Effect.t) -> match e with
          | Yield x -> Some (fun (k' : (a, _) continuation) -> count := !count + x; loop k')
          | _ -> None } in
  let c = loop (fiber (fun () -> for i = 1 to n do perform (Yield i) done; n)) in
  Printf.sprintf "%d continue_with, sum %d" c !count

let tight n =
  let r = try_with (fun () -> let s = ref 0 in for i = 1 to n do s := !s + perform Ask + i land 1 done; !s) ()
      { effc = fun (type a) (e : a Effect.t) -> match e with
          | Ask -> Some (fun (k : (a, _) continuation) -> continue k 2)
          | _ -> None } in
  Printf.sprintf "%d perform/continue, sum %d" n r

let disc n =
  let s = ref 0 in
  for i = 1 to n do
    s := !s + try_with (fun () -> try perform Ask with Boom x -> x) ()
        { effc = fun (type a) (e : a Effect.t) -> match e with
            | Ask -> Some (fun (k : (a, _) continuation) -> discontinue k (Boom (i land 3)))
            | _ -> None }
  done;
  Printf.sprintf "%d discontinued, sum %d" n !s

let twice n =
  let ok = ref 0 and already = ref 0 in
  for i = 1 to n do
    let saved = ref None in
    let r = try_with (fun () -> perform Ask + i) ()
        { effc = fun (type a) (e : a Effect.t) -> match e with
            | Ask -> Some (fun (k : (a, _) continuation) -> saved := Some (Obj.magic k); continue k 1)
            | _ -> None } in
    if r = i + 1 then incr ok;
    match !saved with
    | Some k -> (try ignore (continue (k : (int, int) continuation) 2) with Effect.Continuation_already_resumed -> incr already)
    | None -> ()
  done;
  Printf.sprintf "%d resumed once, %d already resumed" !ok !already

let stale n =
  let already = ref 0 and sum = ref 0 and body = ref "" in
  for _ = 1 to n do
    let saved = ref [] in
    ignore (try_with (fun () -> let x = perform Ask in let y = perform Ask in body := Printf.sprintf "%d %d" x y; x + y) ()
        { effc = fun (type a) (e : a Effect.t) -> match e with
            | Ask -> Some (fun (k : (a, _) continuation) -> saved := Obj.magic k :: !saved;
                            if List.length !saved = 1 then continue k 1 else -1)
            | _ -> None });
    let k1 : (int, int) continuation = List.nth !saved 1 in
    (try ignore (continue k1 10) with Effect.Continuation_already_resumed -> incr already);
    let k2 : (int, int) continuation = List.hd !saved in
    (try sum := !sum + continue k2 20 with Effect.Continuation_already_resumed -> ())
  done;
  Printf.sprintf "%d, body %s, k1 %d already resumed, k2's sum %d" n !body !already !sum

let unhandled n =
  let top = ref 0 and through = ref 0 in
  for _ = 1 to n do
    (try perform Never with Effect.Unhandled Never -> incr top);
    (try
       try_with (fun () -> perform Never) ()
         { effc = fun (type a) (e : a Effect.t) -> match e with
             | Pass -> Some (fun (k : (a, _) continuation) -> continue k ())
             | _ -> None }
     with Effect.Unhandled Never -> incr through)
  done;
  Printf.sprintf "%d unhandled at the top, %d through a handler" !top !through

let live n =
  let one i () =
    let st = ref (fun () -> 0) in
    st := (fun () ->
        match_with (fun () -> perform (Yield i); perform (Yield (i + 1))) ()
          { retc = (fun () -> 0); exnc = raise;
            effc = fun (type a) (e : a Effect.t) -> match e with
              | Yield v -> Some (fun (k : (a, _) continuation) -> st := (fun () -> continue k ()); v)
              | _ -> None });
    fun () -> !st () in
  let gens = Array.init n (fun i -> one i ()) in
  let first = Array.fold_left (fun s g -> s + g ()) 0 gens in
  let second = Array.fold_left (fun s g -> s + g ()) 0 gens in
  let third = Array.fold_left (fun s g -> s + g ()) 0 gens in
  Printf.sprintf "%d live, sums %d %d %d" n first second third

let cases = [ "gen", gen; "deep", deep; "shallow", shallow; "tight", tight; "disc", disc; "twice", twice;
              "stale", stale; "unhandled", unhandled; "live", live ]

let sample = [ "gen", 1000; "deep", 100; "shallow", 1000; "tight", 1000; "disc", 100; "twice", 100; "stale", 100; "unhandled", 100;
               "live", 100 ]

let () =
  match Sys.argv with
  | [| _; c; n |] -> Printf.printf "%s %s\n" c ((List.assoc c cases) (int_of_string n))
  | _ -> List.iter (fun (c, n) -> Printf.printf "%s %s\n" c ((List.assoc c cases) n)) sample
