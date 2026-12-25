{-# LANGUAGE NoMonomorphismRestriction, BangPatterns #-}
-- haskell-words-1224: a pattern binding under NoMonomorphismRestriction is abstracted over its constraints as GHC abstracts it;
-- a banged one that takes dictionaries is a function, which its force does not enter
module Main where
import Control.Exception
data P a b = P a b
(p, q) = (\x -> x + 1, \y -> y * 2)
P r s | True = P 1 2
[u, v] = [10, 20]
main = do
  print (p 1, p 2.5)
  print (q 3, q 1.5)
  print (r + 1.5, r + (1 :: Int), s)
  print (u / 4, v `div` (3 :: Int))
  let (a, b) = ((+ 1), 7)
      ~(c, _) = (negate, ())
      f z = let (g, h) = ((z +), z) in (g 1, h)
  print (a 1, a 2.5, b)
  print (c 3, c 1.5, f 2, f 0.5)
  print (let (x, y) = (y + 1, 5) in (x, y))
  r <- try (evaluate (let !(a, b) = if b > 100 then undefined else error "loop" in 'w'))
  print (either (\e -> takeWhile (/= '\n') (show (e :: ErrorCall))) show r)
  r <- try (evaluate (let !(a, _) = (error "forced" :: (Int, Int)) in 'z'))
  print (either (\e -> takeWhile (/= '\n') (show (e :: ErrorCall))) show r)
