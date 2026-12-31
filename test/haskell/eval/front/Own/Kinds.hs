{-# LANGUAGE GHC2021, DataKinds, TypeFamilies, GADTs, UndecidableInstances #-}
-- hsi-partial-sig-1230: ImportedKinds' module: equations, instances and existentials apart in kind alone
module Own.Kinds where
import Data.Kind
import Data.Proxy
import Data.Type.Ord
import GHC.TypeLits
type Nm :: k -> Symbol
type family Nm a where
  Nm (a :: Symbol) = "sym"
  Nm (a :: Natural) = "nat"
  Nm (a :: Bool) = "bool"
  Nm (a :: Type) = "type"
type Op :: k -> Symbol
type family Op a
type instance Op (a :: Symbol) = "Sym"
type instance Op (a :: Natural) = "Nat"
type instance Op (a :: Bool) = "Bool"
type instance Op (a :: Type) = "Type"
class Cl (a :: k) where cl :: Proxy a -> String
instance Cl (a :: Symbol) where cl _ = "S"
instance Cl (a :: Natural) where cl _ = "N"
instance Cl (a :: Bool) where cl _ = "B"
instance Cl (a :: Type) where cl _ = "T"
instance Cl (a :: Type -> Type) where cl _ = "F"
type D :: k -> Type
data family D a
data instance D (a :: Symbol) = DS deriving Show
data instance D (a :: Natural) = DN Int deriving Show
data Col = Red | Blue
type instance Compare (a :: Col) b = 'GT
type instance Compare (a :: Bool) b = 'LT
type Pick :: Ordering -> Symbol
type family Pick o where { Pick 'LT = "lt"; Pick 'EQ = "eq"; Pick 'GT = "gt" }
data Some = forall (a :: Natural). KnownNat a => Some (Proxy a)
data Any1 where { Any1 :: forall (a :: Bool). Proxy a -> Any1 }
data Ty = forall a. Ty (Proxy (a :: Type))
type family Size (a :: Symbol) :: Natural where { Size "ab" = 2; Size a = 0 }
