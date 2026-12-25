{-# LANGUAGE GADTs, TypeFamilies #-}
import Data.Type.Equality
r :: Int :~: Int
r = Refl
g :: Bool -> Int :~: Int
g b = if b then Refl else r
h :: [a :~: b] -> a -> [b]
h es a = [castWith e a | e <- es]
data D a b where D :: (a ~ b) => D a b
k :: D a b -> a -> b
k D x = x
main = do
  putStrLn (f2 (> 2) (3 :: Int) ++ f2 head "xy" ++ f3 [1, 2, 3 :: Int])
  print (castWith r 1, castWith (g True) 2, castWith (g False) 3)
  let e = Refl in print (h [e, Refl, trans Refl r] 4, k D 'c', maybe 0 (`castWith` 5) (Just Refl))
  print (Refl :: Int :~: Int, Just (HRefl :: Int :~~: Int), eqR (Refl :: Int :~: Int))
eqR :: a :~: b -> Bool
eqR Refl = True
type family Ret a where { Ret Int = Bool; Ret [a] = a }
f2 :: (Ret a ~ r, Show r) => (a -> r) -> a -> String
f2 g = show . g
f3 :: forall a b. (a ~ [b], Show b) => a -> String
f3 = concatMap show
