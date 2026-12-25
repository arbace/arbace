{-# LANGUAGE DataKinds, TypeFamilies, UndecidableInstances #-}
import GHC.TypeLits
import Data.Type.Ord (Max, Min, type (<?), type (>=?), Compare, OrdCond)
import Data.Proxy
f :: (KnownNat n, 1 <= n) => Proxy n -> Integer
f p = natVal p - 1
newtype Vec (n :: Nat) a = Vec [a]
hd :: (1 <= n) => Vec n a -> a
hd (Vec (x : _)) = x
hd _ = error "empty"
type family Pick (o :: Ordering) :: Symbol where { Pick 'LT = "lt"; Pick 'EQ = "eq"; Pick 'GT = "gt" }
main = do
  print (f (Proxy @5), natVal (Proxy @(Max 3 4)), natVal (Proxy @(Min 3 4)))
  print (hd (Vec "ab" :: Vec 2 Char), symbolVal (Proxy @(Pick (Compare "a" "b"))), symbolVal (Proxy @(Pick (Compare 7 7))))
