{-# LANGUAGE ConstraintKinds, GADTs, RankNTypes, ViewPatterns #-}
module Main where
-- a lazy pattern's variables use what the patterns before it bound: a dictionary, a view's function (they were dead runs)
data Dict c where Dict :: c => Dict c
g :: Dict (Show a) -> a -> String
g Dict ~(show -> s) = s ++ "!"
n :: Dict (Num a, Eq a, Show a) -> (a, a) -> String
n Dict ~(1, y) = show y
f :: (Int -> Int) -> (Int, Int) -> Int
f h ~(h -> a, b) = a * b
p :: (Int, (Int, Int)) -> Int
p (k, ~(subtract k -> a, _)) = a
h :: Show a => Dict (Eq a) -> Maybe a -> String
h ~Dict ~(Just x) = show x
k :: Dict (Show a) -> (a, a) -> String
k d ~(x, y) = case d of Dict -> show x ++ show y
z :: (Dict (Show a), a) -> String
z ~(Dict, show -> s) = s
lz :: Dict (Show a) -> Int
lz ~Dict = 7
main :: IO ()
main = do
  putStrLn (z (Dict, 'z') ++ g Dict True ++ n Dict (1 :: Int, 2) ++ h Dict (Just 'c') ++ k Dict (1, 2))
  print (f (+ 1) (2, 5), p (3, (10, undefined)), lz undefined)
