external sum : int array -> int -> int = "sum"
external sort : int array -> int -> unit = "sort"
external halve : float array -> int -> unit = "halve"
let () =
  let a = [|3; 1; 2|] and f = [|1.0; 5.0|] in
  sort a 3; halve f 2;
  Printf.printf "%d %d %d, %d, %g %g\n" a.(0) a.(1) a.(2) (sum a 3) f.(0) f.(1)
