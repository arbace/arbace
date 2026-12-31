{-# LANGUAGE GHC2021, DataKinds #-}
-- hsi-partial-sig-1230: a type family's equations, a data family's and a class's instances that differ in their variables' kinds
-- alone, and existentials' kinds, declared in another module: the kinds cross the interface (the first was taken for any). The
-- expected output is GHC 9.14.1's
module Main (main) where
import Data.Proxy
import Data.Type.Ord
import GHC.TypeLits
import Own.Kinds
main :: IO ()
main = do
  putStrLn (symbolVal (Proxy @(Nm 3)) ++ symbolVal (Proxy @(Nm "c")) ++ symbolVal (Proxy @(Nm 'True)) ++ symbolVal (Proxy @(Nm Int)))
  putStrLn (symbolVal (Proxy @(Op 3)) ++ symbolVal (Proxy @(Op "c")) ++ symbolVal (Proxy @(Op 'True)) ++ symbolVal (Proxy @(Op Int)))
  putStrLn (size (Proxy @"ab") ++ size (Proxy @"abc"))
  putStrLn (cl (Proxy @3) ++ cl (Proxy @"c") ++ cl (Proxy @'True) ++ cl (Proxy @Int) ++ cl (Proxy @Maybe))
  print (DS :: D "x", DN 3 :: D 4)
  putStrLn (symbolVal (Proxy @(Pick (Compare 'Red 'Blue))) ++ symbolVal (Proxy @(Pick (Compare 'True 'False)))
            ++ symbolVal (Proxy @(Pick (Compare 3 9))) ++ symbolVal (Proxy @(Pick (Compare "b" "a"))))
  putStrLn (some (Some (Proxy @3)) ++ (case Any1 (Proxy @'True) of Any1 p -> cl p) ++ (case Ty (Proxy @Int) of Ty p -> cl p))
  where some (Some p) = cl p ++ show (natVal p)
-- the kind of a family's application that does not reduce here is its declaration's
size :: forall a. KnownNat (Size a) => Proxy a -> String
size _ = cl (Proxy @(Size a)) ++ show (natVal (Proxy @(Size a)))
