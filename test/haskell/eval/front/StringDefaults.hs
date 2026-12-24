{-# LANGUAGE OverloadedStrings #-}
-- haskell-ostr-1224, haskell-join-1224: OverloadedStrings' literals default to String
module Main where
g x = "p" == x
h = show "r"
k :: Show a => a -> String
k a = show (a, "in")
main = do
  let z = "loc"
      w = (z, z)
  print (g "p", h, k 1, w, words "a b", [show "l", "m"])
  mapM_ print ["i", "j"]
  print (maximum ["q", "r"], lookup "k" [("k", "v")])
