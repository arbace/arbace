{-# LANGUAGE GHC2021, NoMonomorphismRestriction #-}
-- hsi-partial-sig-1230: a pattern's variables with signatures that have constraints, which only NoMonomorphismRestriction allows
-- (GHC-16675 without it): each takes its own signature's dictionaries, in its own group too; type applications take the variables
-- as written. The expected output is GHC 9.14.1's
module Main (main) where

import Data.Int

x :: Num a => a
(x, z) = (5, 6)

y :: Show b => b -> String
(y, _) = (show, ())

s :: (Show a, Num a) => a -> String
(s, _) = (\n -> show (n + 1), "")

r, q :: Integral a => a
[r, q] = [7, 8 `div` 3]

c :: (Enum a, Eq a) => a -> Int
(c, _) = (\v -> if v == toEnum 0 then 0 else 1 + c (pred v), ())

choose :: forall b a. (Show a, Show b) => a -> b -> String
(choose, _) = (\a b -> show b ++ show a, c 'b')

main :: IO ()
main = do
  print (x :: Int, x :: Double, z :: Int, z :: Double)
  putStrLn (y 'c' ++ y True)
  putStrLn (s (1 :: Int) ++ s 1.5)
  print (r :: Int, q :: Integer, c 'c', c True)
  putStrLn (choose @Int8 @Integer 200 (-56))
  print (loc 3)
  where
    loc n = (a 1 :: Int, a 2 :: Integer, b) where
      a :: Num w => w -> w
      (a, b) = (\k -> k * 2, n + 1)
