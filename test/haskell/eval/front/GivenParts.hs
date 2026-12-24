{-# LANGUAGE ExistentialQuantification #-}
-- haskell-join-1224: a wanted that a signature's or a pattern's givens solve in part, its other part defaulted later
module Main where
import qualified Data.Map as M
k :: Show a => a -> String
k a = show (a, 1)
class C a where
  c :: a -> String
  d :: Show b => a -> b -> String
instance C Int where
  c n = show (n, 2)
  d n b = show (Just (b, 3), n)
instance Show a => C [a] where
  c xs = show (map (\x -> (x, 0.5)) xs, 7)
  d xs b = show (Right (xs, b) `asTypeOf` Left 1)
data E = forall a. (Show a, Eq a) => E a
e :: E -> String
e (E x) = show ([(x, 1)], x == x)
o :: (Ord a, Num b, Show b) => a -> a -> b -> (Bool, String)
o x y z = ((x, 1) < (y, 2), show (z + 1, 3 / 2, [Just z]))
f :: (Show a, Integral a) => a -> String
f n = g (n, 4) where g p = show (p, n `div` 2, 2 ^ 3)
h :: (Eq a) => a -> [a] -> Bool
h x ys = (x, 0) `elem` zip ys [0 ..]
main = do
  putStrLn (k 'c')
  putStrLn (c (1 :: Int) ++ d (2 :: Int) "b")
  putStrLn (c "xy" ++ d [True] 'q')
  putStrLn (e (E 'z'))
  print (o 'a' 'a' (2 :: Int))
  putStrLn (f (9 :: Int))
  print (h 'a' "ab", h 'b' "ab")
