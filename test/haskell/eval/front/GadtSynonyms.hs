{-# LANGUAGE PatternSynonyms, GADTs #-}
data Ty a where { TInt :: Ty Int; TBool :: Ty Bool; TFun :: Ty a -> Ty b -> Ty (a -> b); TL :: Show b => Ty b -> Ty [b] }
pattern a :-> b = TFun a b
infixr 5 :->
pattern Bin :: () => (a ~ (Int -> Int)) => Ty a
pattern Bin = TInt :-> TInt
pattern I = TInt
pattern L x = TL x
app :: Ty a -> a -> String
app Bin f = show (f 3); app I n = show n; app (I :-> TBool) f = show (f 1); app (L _) xs = show xs; app _ _ = "fn"
def :: Ty a -> a
def I = 0; def TBool = False; def (_ :-> b) = \_ -> def b; def (L _) = []
main = do
  putStrLn (app Bin (+ 1) ++ app TInt 4 ++ app (TInt :-> Bin) (+) ++ app (I :-> TBool) even ++ app (L I) [1, 2])
  print (def (L I), def (I :-> I) 7)
