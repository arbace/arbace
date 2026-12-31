let sum = List.fold_left (+.) 0.
let mean xs = sum xs /. float_of_int (List.length xs)
