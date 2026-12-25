{-# LANGUAGE TypeFamilies #-}
module Main where
-- an update changes a phantom parameter, and one that only a type family's application mentions
data P a = P { n :: Int, s :: String } deriving Show
f :: P Int -> P Bool
f p = p { n = 2 }
type family F a where { F Int = Bool; F Char = Bool; F Bool = Int }
data K a = K { k :: F a, v :: a }
g :: K Int -> K Char
g x = x { v = 'c' }
main :: IO ()
main = print (f (P 1 "p")) >> print (k (g (K True 1)), v (g (K True 1)))
