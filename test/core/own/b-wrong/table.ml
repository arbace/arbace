external keep : int -> bool = "keep"
let marks = [ ("tea", [ 1; 4; 5; 2 ]); ("milk", [ 3 ]) ]
let average name =
  let kept = List.filter keep (List.assoc name marks) in
  float_of_int (List.fold_left ( + ) 0 kept) /. float_of_int (List.length kept)
