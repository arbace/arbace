{-# LANGUAGE TypeFamilies, RankNTypes, InstanceSigs #-}
-- haskell-join-1224: instance signatures through a type family, and with other bound names
module Main where
type family E a
type instance E [a] = a
type S = Int
class C a where
  g :: a -> E a -> Int
  h :: (forall b. b -> b) -> a -> a
  j :: Show c => a -> c -> String
instance C [x] where
  g :: [x] -> x -> S
  g xs _ = length xs
  h :: (forall z. z -> z) -> [x] -> [x]
  h i = i . reverse
  j :: [x] -> d -> String
  j xs _ = show (length xs)
class D f where { d :: f a -> (a -> b) -> f b; e :: Eq a => f a -> f a -> Bool }
instance D Maybe where
  d :: forall p q. Maybe p -> (p -> q) -> Maybe q
  d m k = fmap k m
  e :: forall a. (Eq a) => Maybe a -> Maybe a -> Bool
  e = (==)
main :: IO ()
main = print (g "abc" 'c', h id "abc", j [1, 2 :: Int] 'x', d (Just 'a') succ, e (Just 1) Nothing)
