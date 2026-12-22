(* CR11-O29's judge (bin/core-kernel ocaml-o24-sample, row unh; the review's F2): Effect.Unhandled raised at a perform keeps the
   perform's frame in its backtrace, on oi's fibers and on the core's. Typed with --debug, run with OCAMLRUNPARAM=b=1; its output
   test/core/kernel/ocaml_o24_unhandled.out (stdout then stderr, oi's), status 2. *)
type _ Effect.t += Lost : int -> unit Effect.t

let inner n = Effect.perform (Lost n); n + 1

let outer n = ignore (inner n); n

let () =
  (try ignore (outer 1) with Effect.Unhandled (Lost n) ->
     Printf.printf "at the top: Unhandled (Lost %d)\n" n;
     Printexc.print_backtrace stdout);
  (try
     Effect.Deep.try_with (fun () -> ignore (outer 2)) ()
       { effc = fun (type a) (e : a Effect.t) -> match e with Lost 3 -> Some (fun k -> Effect.Deep.continue k ()) | _ -> None }
   with Effect.Unhandled (Lost n) ->
     Printf.printf "through a handler: Unhandled (Lost %d)\n" n;
     Printexc.print_backtrace stdout);
  print_endline "uncaught:";
  ignore (outer 4)
