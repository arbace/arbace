{-# LANGUAGE TypeApplications, RankNTypes, PolyKinds, DataKinds, KindSignatures, AllowAmbiguousTypes, ScopedTypeVariables, TypeFamilies #-}
-- haskell-join-1224: a type application takes the binders of an explicit forall in order, used or not, an inferred one ({a}) none
module Main where
import Data.Kind
import Data.Typeable
class Def a where { def :: a -> Int; dk :: forall b. Show b => b -> a -> String; dk b _ = show b }
instance Def Int where def = (+ 1)
instance Def Bool where def _ = 0
u :: forall a b c. (Def a, Show c, Num c) => (Int -> a) -> c -> String
u m c = show (def (m 3), c + 1)
v :: forall {k :: Type} (a :: k) b. (Typeable a, Typeable b) => String
v = show (typeRep (Proxy :: Proxy a), typeRep (Proxy :: Proxy b))
w :: forall a. forall b. (Typeable a, Show b) => b -> String
w b = show (typeRep (Proxy :: Proxy a), b)
x :: (Typeable a, Typeable b) => a -> b -> String
x a b = show (typeOf a, typeOf b)
h :: forall a b. (Show b, Read b) => String -> String
h s = show (read s :: b)
f :: forall k (a :: k). Typeable a => String
f = show (typeRep (Proxy :: Proxy a))
g :: forall a f. f Int -> Int
g _ = 1
main = do
  putStrLn (u @Int @Maybe @Double id 1 ++ u @Bool @3 @Int even 1)
  putStrLn (v @Maybe @Int ++ v @Int @Char ++ v @'True @())
  putStrLn (w @Int 'c' ++ w @Maybe @Bool True)
  putStrLn (x @Int @Double 1 2 ++ x @_ @Int 'c' 2)
  putStrLn (dk @Int @Double 2 3)
  let l :: forall a b. (Read b, Show b) => String -> String
      l s = show (read s :: b)
      p :: forall {a} b. (Show a, Num b, Show b) => a -> b -> String
      p a b = show (a, b)
  putStrLn (l @() @Double "1" ++ p @Double 'c' 1 ++ p @Int True 1)
  putStrLn (h @Int @Double "2" ++ f @Type @Int ++ f @(Type -> Type) @Maybe ++ show (g @Int @Maybe Nothing))
