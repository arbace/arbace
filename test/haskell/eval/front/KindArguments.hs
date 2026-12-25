{-# LANGUAGE PolyKinds, DataKinds, StandaloneKindSignatures, AllowAmbiguousTypes, ScopedTypeVariables #-}
import Data.Kind
import Data.Typeable
class Named (a :: k) where nm :: String
instance Named Int where nm = "Int"
instance Named Maybe where nm = "Maybe"
instance Named 'True where nm = "True"
instance (Named f, Named a) => Named (f a) where nm = nm @_ @f ++ " " ++ nm @_ @a
data P (a :: k) = P deriving Show
type T :: forall k. (k -> Type) -> k -> Type
newtype T f a = MkT (f a)
g (MkT x) = x
main = do
  putStrLn (nm @Type @Int ++ nm @Bool @'True ++ nm @(Type -> Type) @Maybe ++ nm @_ @(Maybe Int))
  print (P @Bool @'False, P @_ @Int, g (MkT @_ @Maybe @Int (Just 3)))
  print (typeRep (Proxy @(T Maybe Int)), typeRep (Proxy @(P 'True)))
