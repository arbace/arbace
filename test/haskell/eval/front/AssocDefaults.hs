{-# LANGUAGE TypeFamilies, UndecidableInstances #-}
import qualified Data.Map as M
class Coll c where
  type Elem c
  type Elem c = Char
  type Key c a
  type Key c a = (Elem c, a)
  toL :: c -> [Elem c]
  key :: c -> a -> Maybe (Key c a)
  key _ _ = Nothing
newtype S = S String
instance Coll S where toL (S s) = s
instance Coll [a] where { type Elem [a] = a; toL = id; key (x : _) y = Just (x, y); key _ _ = Nothing }
instance Coll (M.Map k v) where { type Elem (M.Map k v) = (k, v); toL = M.toList }
main = do { print (toL (S "ab"), toL [1, 2]); print (key [1] 'c', toL (M.fromList [(1, 'x')])); print (key (S "a") True) }
