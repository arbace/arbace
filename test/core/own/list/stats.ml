let mean xs =
  if xs = [] then invalid_arg "mean of nothing";
  List.fold_left ( +. ) 0. xs /. float_of_int (List.length xs)
let double xs = List.map (fun x -> 2 * x) xs
let pairs = List.map (fun s -> (s, String.length s))
