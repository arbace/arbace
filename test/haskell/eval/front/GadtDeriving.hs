{-# LANGUAGE GADTs #-}
import Data.Kind
data V :: Type -> Type where { A :: a -> V a; B :: Int -> V b }
deriving instance Show a => Show (V a)
deriving instance Eq a => Eq (V a)
data W :: Type -> Type where { C :: a -> W a; D :: W a } deriving (Show, Eq, Ord)
data X (f :: Type -> Type) :: Type -> Type where { E :: f a -> X f a }
deriving instance Show (f a) => Show (X f a)
deriving instance Functor f => Functor (X f)
data Vec n a where { Nil :: Vec () a; (:>) :: a -> Vec n a -> Vec (Maybe n) a }
infixr 5 :>
deriving instance Show a => Show (Vec n a)
deriving instance Functor (Vec n)
deriving instance Foldable (Vec n)
deriving instance Traversable (Vec n)
main = do
  print (A 'c', A 1 == B 2, C 'x' < D, fmap (+ 1) (E [1]))
  print (fmap (+ 1) (1 :> 2 :> Nil), sum (1 :> 2 :> Nil), traverse (\x -> [x, x + 1]) (1 :> Nil))
