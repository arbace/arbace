{-# LANGUAGE GADTs, RankNTypes #-}
-- haskell-join-1224: one field of a quantified type in two constructors
module Main where
data R a = R1 { f :: forall s. s -> (s, a), n :: Int } | R2 { f :: forall t. t -> (t, a), m :: a }
data G a where
  G1 :: { gx :: b, gy :: Int } -> G b
  G2 :: { gx :: c } -> G c
main :: IO ()
main = do
  print (f (R1 (\s -> (s, 'a')) 1) True, f (R2 { f = \t -> (t, 2 :: Int), m = 3 }) "s")
  print (gx (G1 'x' 1), gx (G2 True), gy (G1 'x' 5))
