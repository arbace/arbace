{-# LANGUAGE GADTs, TypeFamilies, DataKinds, PolyKinds, StandaloneKindSignatures, DerivingVia #-}
{-# LANGUAGE DerivingStrategies, DeriveAnyClass, RoleAnnotations, TypeFamilyDependencies #-}
{-# LANGUAGE LinearTypes, RequiredTypeArguments, TypeAbstractions, ExplicitNamespaces, FunctionalDependencies #-}
{-# LANGUAGE DefaultSignatures, QuantifiedConstraints, RankNTypes, ExistentialQuantification, TypeOperators #-}
module S2 where

import Data.Kind (Type, Constraint)

type role Proxy phantom
type Proxy :: forall k. k -> Type
data Proxy a = Proxy

type family F a = r | r -> a where
  F Int = Bool
  F (Maybe a) = [a]

type family G a :: Type
type instance G Int = Char

data family D a
data instance D Int = DInt Int deriving stock (Eq, Show)
newtype instance D Bool = DBool Bool deriving newtype Num

class (Monad m) => MonadState s m | m -> s where
  type St m :: Type
  type St m = Int
  data Assoc m
  get :: m s
  default get :: (m ~ IO) => m s
  get = undefined
  {-# MINIMAL get #-}

instance MonadState Int IO where
  type St IO = Int
  data Assoc IO = AIO
  get = return 0
  {-# INLINE get #-}

data E where
  E1 :: forall a. Show a => a -> E
  E2 :: { unE :: Int } -> E
  E3, E4 :: Int %1 -> E

data Ex = forall a. Show a => Ex a | Ex2 (forall b. b -> b)

newtype Wrap = Wrap Int
  deriving (Show) via Int
  deriving anyclass (C)
  deriving stock Eq

deriving via Int instance Num Wrap
deriving stock instance Ord Wrap

lin :: a %1 -> a
lin x = x
lin2 :: a %m -> a
lin2 x = x

vis :: forall a -> Show a => a -> String
vis t = show

abst :: forall a. a -> a
abst @a x = x

qc :: (forall x. Eq x => Eq (f x)) => f Int -> Bool
qc = undefined

kinds :: forall (k :: Type) (a :: k). Proxy a -> Proxy '[ 'True, False ] -> Proxy '(1, "s")
kinds _ _ = Proxy

{-# RULES "f/id" forall x. f (f x) = x ; "g" [~1] forall (y :: Int). g y = y #-}
{-# SPECIALISE f :: Int -> Int #-}
{-# SPECIALIZE INLINE [2] g :: Int -> Int #-}
{-# ANN module "ann" #-}
{-# ANN type Wrap (Just 1) #-}
{-# ANN f "fn" #-}
{-# COMPLETE E1, E2 :: E #-}
{-# OPAQUE g #-}
{-# NOINLINE [~3] h #-}
foreign import ccall unsafe "string.h strlen" c_strlen :: Ptr CChar -> IO CSize
foreign export ccall "hs_f" f :: Int -> Int
default (Int, Double)
infixl 6 <+>, `plus`
type (+) a b = Either a b
type data TD = TA | TB
f = undefined
g = undefined
h = undefined
