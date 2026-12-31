{-# LANGUAGE GHC2021, DataKinds #-}
-- hsi-partial-sig-1230: a type variable's kind implied by its context, as GHC infers it (GHC.Tc.Gen.HsType's tc_top_lhs_type: the
-- whole instance type or signature is solved, then generalised): instances alike but for that kind, of another module and of this
-- one, and signatures. The expected output is GHC 9.14.1's
module Main (main) where
import Data.Proxy
import GHC.TypeLits
import Own.Contexts
class L a where l :: Proxy a -> String
instance KnownNat a => L a where l x = "own nat " ++ show (natVal x) ++ e x
instance KnownSymbol a => L a where l x = "own sym " ++ symbolVal x ++ e x
instance Mark a => E (Proxy a) where e _ = "/PS"
instance Small a => E (Proxy a) where e _ = "/PN"
byContext :: (KnownNat a) => Proxy a -> String
byContext x = cl x ++ l x ++ e x
byType :: SNat a -> Proxy a -> String
byType _ x = e x
byClass :: Small a => Proxy a -> String
byClass x = d x ++ e (wrap x)
wrap :: Proxy a -> Proxy (Proxy a)
wrap _ = Proxy
main :: IO ()
main = do
  putStrLn (cl (Proxy @3) ++ ", " ++ cl (Proxy @"x") ++ ", " ++ cl (Proxy @Maybe))
  putStrLn (d (Proxy @3) ++ ", " ++ d (Proxy @'True) ++ ", " ++ d (Proxy @"m"))
  putStrLn (q (Proxy @4) ++ ", " ++ q (Proxy @"q"))
  putStrLn (p (Proxy @5) ++ ", " ++ p (Proxy @"p"))
  putStrLn (symbolVal (Proxy @(F 3)) ++ ", " ++ symbolVal (Proxy @(F 4)) ++ ", " ++ symbolVal (Proxy @(F "f")))
  putStrLn (l (Proxy @6) ++ ", " ++ l (Proxy @"l"))
  putStrLn (byContext (Proxy @8) ++ ", " ++ byType (natSing @9) (Proxy @9) ++ ", " ++ byClass (Proxy @3))
  putStrLn (e (wrap (Proxy @3)) ++ e (wrap (Proxy @"m")))
