{-# LANGUAGE RecordWildCards, NamedFieldPuns #-}
data S = S { count :: Int, out :: [Int] }
main = do
  let S{count, out} = S 1 [2]
  print (count, out)
