{-# LANGUAGE Haskell2010, BangPatterns #-}
-- hsi-partial-sig-1230: a type signature of a variable that a pattern binds (Haskell 2010 §4.4.1, §4.4.3.2, §4.5.5): its type is
-- the one written, at the top level and in let, where, guards, do and a comprehension, under a lazy, a banged and a nested pattern,
-- and it breaks a binding group as a function's signature does (§4.5.1). The expected output is GHC 9.14.1's
module Main (main) where

import Data.Int
import Data.Word

hi, lo :: Int8
(hi, lo) = (fromIntegral (200 :: Int), 5)

one :: Word8
(one, two) = (300 - 1, 7)

neg :: Double
Just neg = Just 5

p :: Word8
[p, _, q] = [1, 2, 250 + 10]

inner :: Int8
((_, Just inner), rest@(more : _)) | hi < 0 = ((True, Just 130), "ab")
                                   | otherwise = ((False, Nothing), "")
rest :: String

data R = R { ra :: Int, rb :: Integer }

rx :: Int
R { ra = rx, rb = ry } = R 3 4

-- a type of any type, with no constraint, holds under the monomorphism restriction
same, same' :: a -> a
(same, same') = (\x -> x, id)

first :: a -> b -> a
second :: a -> b -> b
(first, second) = (const, \_ y -> y)

none :: [a]
count :: Int
(none, count) = ([], 3)

-- through the variables themselves
xs :: [Word8]
(xs, n) = (take 3 (200 : map (+ 100) xs), length xs)

len :: Int
(len, desc) = (length (sh 'a') + length (sh True), sh len)

sh v = if null xs then show len else show v

main :: IO ()
main = do
  print (hi, lo, one, two, neg, p, q)
  print (inner, more, rest, rx, ry)
  print (same 'c', same True, same' 'd', same' ())
  print (first 1 'c', second 1 'c', first 'x' (), none :: [Int], length (none :: String), count)
  print (xs, n, len, desc)
  let u :: Double
      v :: Int8
      (u, v) = (7, 100 + 100)
      !(w, x) = (100 + 100, 1)
      w :: Int8
      ~(y, z) = (3, y / 2)
      y :: Float
      twice :: a -> [a]
      (twice, m) = (\e -> [e, e], twice 'c' ++ twice (head "x"))
  print (u, v, w, x, y, z)
  print (twice 1, twice 'z', m)
  print (k 3)
  print [i | let { i :: Int8; (i, _) = (200, 'c') }]
  print (guarded 1)
  where
    k c = a + fromIntegral b where
      b :: Int8
      (a, b) = (c, 255)
    guarded c | let { g :: Int8; (g, h) = (201, c) }, g < h = g
              | otherwise = 0
