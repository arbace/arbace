{-# LANGUAGE RoleAnnotations, GADTs, PolyKinds, KindSignatures #-}
module Own.Roles where
-- the module that ../ImportedRoles.hs imports
import Data.Kind (Type)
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
