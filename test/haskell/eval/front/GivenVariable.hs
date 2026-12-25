{-# LANGUAGE ConstraintKinds, TypeFamilies, DataKinds, UndecidableSuperClasses, UndecidableInstances, FlexibleContexts #-}
import Data.Kind
data Some (c :: Type -> Constraint) = forall a. c a => Some a
class (Show a, Num a) => SN a
instance (Show a, Num a) => SN a
f :: Some SN -> String
f (Some a) = show (a + 1)
data HL c where { Nl :: HL c; (:&) :: c a => a -> HL c -> HL c }
infixr 5 :&
mapH :: (forall a. c a => a -> r) -> HL c -> [r]
mapH _ Nl = []
mapH g (x :& xs) = g x : mapH g xs
data Dict c = c => Dict
w :: Dict (Show a, Eq a) -> a -> a -> String
w Dict a b = show (a, a == b)
sub :: Dict (Ord a) -> Dict (Eq a)
sub Dict = Dict
type C2 a = (Show a, Num a)
data T = forall a. C2 a => T a | forall b. (Show b, b ~ Int) => U b
t (T a) = show (a + 1)
t (U b) = show (b + 1)
type family All (c :: k -> Constraint) (xs :: [k]) :: Constraint where { All c '[] = (); All c (x : xs) = (c x, All c xs) }
data H xs where { HN :: H '[]; HC :: x -> H xs -> H (x : xs) }
sh :: All Show xs => H xs -> [String]
sh HN = []
sh (HC x xs) = show x : sh xs
main = do
  putStrLn (f (Some (2 :: Int)))
  print (mapH @Show show (1 :& 'c' :& "s" :& Nl))
  putStrLn (w Dict 'a' 'b')
  print (case sub (Dict :: Dict (Ord Int)) of Dict -> (3 :: Int) == 3)
  print (t (T 2.5), t (U 3), sh (HC 1 (HC 'c' HN)))
