{-# LANGUAGE PartialTypeSignatures, ScopedTypeVariables, TypeApplications, AllowAmbiguousTypes, GADTs #-}
-- hsi-partial-sig-1230: a signature `_ => T` is T with inferred constraints: T holds (n is a Word8, not an Integer), and the
-- monomorphism restriction does not
module Main (main) where
import Data.Int
import Data.Word

sh :: _ => a -> String
sh = show

n :: _ => Word8
n = fromIntegral (300 :: Int)

w :: _ => Int8 -> Int8
w = (+ 100)

plus :: _ => a -> a -> a
plus = (+)

least :: forall a. _ => String
least = show (minBound :: a)

pair :: _ => _ -> a -> [a]
pair b x = if b == 1 then [x, x + 1] else []

even', odd' :: _ => a -> Bool
even' k = if k == 0 then True else odd' (k - 1)
odd' k = if k == 0 then False else even' (k - 1)

data E a where
  I :: Int -> E Int
  B :: Bool -> E Bool

eval :: _ => E a -> b -> (a, String)
eval (I k) y = (k + 1, show y)
eval (B b) y = (not b, show y)

local :: Int -> String
local z = g 'a' ++ g True where
  g :: _ => b -> String
  g = \y -> show y ++ show z

main :: IO ()
main = do
  putStrLn (sh 'q' ++ sh (Just True))
  print (n, w 100, plus 1 (2 :: Int), plus 0.5 (1 :: Double))
  putStrLn (least @Bool ++ least @Int8)
  print (pair (1 :: Int) (2 :: Int), pair (1 :: Double) (2.5 :: Double))
  print (even' (4 :: Int), odd' (4 :: Integer))
  print (eval (I 1) 'c', eval (B True) ())
  putStrLn (local 3)
