{-# LANGUAGE UndecidableInstances #-}
newtype Fix f = Fix (f (Fix f))
deriving instance Show (f (Fix f)) => Show (Fix f)
deriving instance Eq (f (Fix f)) => Eq (Fix f)
data LF a r = N | C a r deriving (Show, Eq)
data Free f a = Pure a | Free (f (Free f a))
deriving instance (Eq a, Eq (f (Free f a))) => Eq (Free f a)
deriving instance (Show a, Show (f (Free f a))) => Show (Free f a)
data Cof f a = a :< f (Cof f a)
deriving instance (Show a, Show (f (Cof f a))) => Show (Cof f a)
main = do
  print (Fix (C 1 (Fix N)), Fix (C 'a' (Fix N)) == Fix N)
  print (Free (Just (Pure 1)) == Pure 2, Free (C 2.5 (Free [] `seq` Pure 'x')))
  print (1 :< [2 :< [], 3 :< []])
