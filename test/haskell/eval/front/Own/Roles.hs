{-# LANGUAGE RoleAnnotations, StandaloneKindSignatures, GADTs, PolyKinds, KindSignatures, MagicHash, UnboxedTuples, FlexibleContexts, RankNTypes #-}
module Own.Roles where
-- the module that ../ImportedRoles.hs imports
import Data.Coerce (Coercible)
import Data.Kind (Type)
import GHC.Exts (State#, realWorld#)
newtype Ptr' (a :: Type) = Ptr' Int deriving Show
data Tag t = Tag deriving Show
type role Tag phantom
data Px (f :: k) = Px deriving Show
data Pair a b = Pair a b deriving Show
newtype App f a = App (f a)
type role Set' nominal
newtype Set' a = Set' [a] deriving Show
newtype Hide a = MkHide [a]
hide :: [a] -> Hide a
hide = MkHide
size :: Hide a -> Int
size (MkHide xs) = length xs
data G a where { GI :: Int -> G Int; GB :: Bool -> G Bool }
newtype Age = Age Int deriving Show
type K :: forall k. k -> Type -> Type
data K a b = K b deriving Show
-- State#'s parameter is nominal, an unboxed tuple's representational, as Coercible's
newtype Act s a = Act (State# s -> (# State# s, a #))
run :: (forall s. Act s a) -> a
run (Act f) = case f realWorld# of (# _, x #) -> x
data Co a b where Co :: Coercible a b => Co a b
