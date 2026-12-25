{-# LANGUAGE GADTs, LinearTypes, RoleAnnotations, ConstraintKinds, DataKinds #-}
module Main where
import Data.Coerce
import Data.Kind
-- the roles of declarations in GADT syntax: a parameter that no constructor fixes is as its uses say
newtype Age = Age Int deriving (Show, Eq)
data P a where P :: a -> b -> P a
data L a b where { L :: a %1 -> L a b; M :: b -> [a] -> L a b }
data K :: Type -> Type where { K :: { kv :: a, kn :: Int } -> K a; KN :: K a }
type role Tagged phantom representational
newtype Tagged t a where Tagged :: { untag :: a } -> Tagged t a
data E f a where E :: Show b => f a -> b -> E f a
type role S representational nominal
data S c a where S :: c a => a -> S c a
data N = Z | Suc N
data V n a where { Nil :: V 'Z a; (:>) :: a -> V n a -> V ('Suc n) a }
infixr 5 :>
toL :: V n a -> [a]
toL Nil = []
toL (x :> r) = x : toL r
ages :: V n Int -> V n Age
ages = coerce
main :: IO ()
main = do
  case coerce (P 1 'x' :: P Int) :: P Age of P a _ -> print a
  case coerce (L 2 :: L Int Bool) :: L Age Bool of { L a -> print a; M _ _ -> print 0 }
  case coerce (M (Age 5) [6] :: L Int Age) :: L Age Int of { M b as -> print (b, as); L _ -> print 0 }
  print (kv (coerce (K 3 4 :: K Int) :: K Age))
  print (untag (coerce (Tagged 4 :: Tagged Int Int) :: Tagged Bool Age))
  case coerce (E (Just 7) 'c' :: E Maybe Int) :: E Maybe Int of E m b -> putStrLn (show m ++ show b)
  print (toL (ages (1 :> 2 :> Nil)))
