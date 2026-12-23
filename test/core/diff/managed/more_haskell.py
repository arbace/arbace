"""What more.py's programs have of Haskell's own. The texts stand in a do block: a line a statement."""
import print_haskell as h

PRELUDE = r'''class Show' a where { sh :: a -> String; sh x = shs [x] ""; shs :: [a] -> ShowS; shs l r = concatMap sh l ++ r; {-# MINIMAL sh | shs #-} }
instance Show' Int where { sh n = '#' : show n }
instance Show' Bool where { shs l r = map (\b -> if b then 't' else 'f') l ++ r }
instance Show' a => Show' (Maybe a) where { sh = maybe "-" sh }
instance (Show' a, Show' b) => Show' (Either a b) where { sh = either (('L' :) . sh) (('R' :) . sh) }
instance Show' a => Show' [a] where { sh l = '<' : shs l ">" }
class Show' a => Num' a where { zero :: a; plus :: a -> a -> a; plus _ x = x; sumUp :: [a] -> a; sumUp = foldr plus zero; times :: Int -> a -> a; times n x = sumUp (replicate n x) }
instance Num' Int where { zero = 0; plus = (+) }
instance Num' Bool where { zero = False }
instance Num' a => Num' (Maybe a) where { zero = Nothing; plus (Just a) (Just b) = Just (plus a b); plus a Nothing = a; plus Nothing b = b }
newtype MaxI = MaxI Int deriving (Eq, Show)
instance Semigroup MaxI where { MaxI a <> MaxI b = MaxI (max a b) }
instance Monoid MaxI where { mempty = MaxI minBound }
data Tree a = Tip | Bin (Tree a) a (Tree a)
instance Functor Tree where { fmap _ Tip = Tip; fmap f (Bin l x r) = Bin (fmap f l) (f x) (fmap f r) }
instance Foldable Tree where { foldr _ z Tip = z; foldr f z (Bin l x r) = foldr f (f x (foldr f z r)) l }
instance Traversable Tree where { traverse _ Tip = pure Tip; traverse f (Bin l x r) = Bin <$> traverse f l <*> f x <*> traverse f r }
insertT :: Ord a => a -> Tree a -> Tree a
insertT x Tip = Bin Tip x Tip
insertT x t@(Bin l y r) = case compare x y of { LT -> Bin (insertT x l) y r; GT -> Bin l y (insertT x r); EQ -> t }
data Cfg = Cfg { cName :: String, cN :: !Int, cL :: [Int] } | Off { cName :: String } deriving (Eq, Ord, Show)
data Ex where { EI :: Int -> Ex; EAdd :: Ex -> Ex -> Ex; EMul :: Ex -> Ex -> Ex; EVar :: String -> Ex; ELet :: String -> Ex -> Ex -> Ex }
evalE :: [(String, Int)] -> Ex -> Either String Int
evalE _ (EI n) = Right n
evalE r (EAdd a b) = (+) <$> evalE r a <*> evalE r b
evalE r (EMul a b) = do { x <- evalE r a; if x == 0 then return 0 else (x *) <$> evalE r b }
evalE r (EVar v) = maybe (Left ("unbound " ++ v)) Right (lookup v r)
evalE r (ELet v a b) = evalE r a >>= \x -> evalE ((v, x) : r) b
infixl 6 |+|
(|+|) :: Int -> Int -> Int
a |+| b = a * 10 + b
'''


def FILL(g, k, vs):
    names = [v[0] for v in vs]
    if k.startswith(";"):
        return h.body(g, names)
    if k.startswith("p "):
        return h.pure(g, names, k[2:])
    if k.startswith("a "):
        return h.act(g, names, k[2:])
    assert not names, k
    return h.hole(g, k)


MORE = {
    "irrefutable": ["let { $x :: Int; $x = ⟦I⟧; f ~($a, $b) n = if n > 3 then n else $a + $b * n; g ($a, $b) n = if n > (3 :: Int) then n else $a + $b * n; f, g :: (Int, Int) -> Int -> Int }\nout § (show (f undefined 5, f ($x, 2) 1, f (1, undefined) 9))\nout § (show (g (1, undefined) 9))\nlet { (p, q) = if $x > 0 then ($x, p + 1) else (q - 1, 5) :: (Int, Int); ~[r, s] = [p, q]; (u : _, !v) = ([p ..], q) }\nout § (show (p, q, r + s, u, v))\nlet { [one, two] = take (⟦p I:$x⟧ `mod` 4) [$x ..] }\nout § (show $x)\nout § (show (one + two))",
                    "let { lazyL ~(x : xs) n = if n == 0 then [] else x : lazyL xs (n - 1); lazyL :: [Int] -> Int -> [Int] }\nout § (show (lazyL (1 : 2 : undefined) 2))\nout § (show (lazyL (⟦L⟧ :: [Int]) 3))\nlet { (a, b) | ⟦p B:⟧ = (1, ⟦p I:⟧) | otherwise = (b * 2, 4) :: (Int, Int) }\nout § (show (a, b))"],
    "infinite": ["let { $x :: Int; $x = ⟦I⟧; primes = sieve [2 ..]; sieve (p : r) = p : sieve [n | n <- r, n `mod` p /= 0]; sieve [] = []; collatz n = takeWhile (/= 1) (iterate (\\k -> if even k then k `div` 2 else 3 * k + 1) n) ++ [1]; primes, collatz' :: [Int]; collatz' = collatz (abs $x `mod` 97 + 1); sieve :: [Int] -> [Int]; collatz :: Int -> [Int] }\nout § (show (take 12 primes, takeWhile (< 30) (dropWhile (< 11) primes)))\nout § (show (length collatz', maximum collatz'))\nout § (show (take 5 (cycle (⟦L⟧ :: [Int]))))\nout § (show (take 7 [$x, $x + 3 ..], take 3 [$x, $x - 1 ..], [1, 3 .. 10 :: Int], [10, 7 .. -5 :: Int], [5 .. 1 :: Int], ['a' .. 'e'], [1.0, 1.5 .. 3.2 :: Double]))",
                 "let { tri = scanl1 (+) [1 :: Int ..]; pas = iterate (\\r -> zipWith (+) (0 : r) (r ++ [0])) [1 :: Int]; ham = 1 : merge (map (2 *) ham) (map (3 *) ham); merge a@(x : xs) b@(y : ys) = case compare x y of { LT -> x : merge xs b; EQ -> x : merge xs ys; GT -> y : merge a ys }; merge _ _ = []; ham :: [Int]; merge :: [Int] -> [Int] -> [Int] }\nout § (show (tri !! 40, pas !! 6, take 15 ham))\nout § (show (zip3 [1 :: Int ..] \"abc\" (⟦L⟧ :: [Int]), lookup (⟦I⟧ `mod` 50) (zip [0 ..] tri), elem 8 ham, (fst . head . filter ((> 100) . snd)) (zip [0 :: Int ..] tri)))\nout § (show (foldr (\\x k n -> if x > n then n else k (n - x)) id ham (100 :: Int)))",
                 "let { t = Bin (Bin Tip 1 t') 2 t; t' = fmap (+ ⟦p I:⟧) t; path [] (Bin _ x _) = x; path (d : ds) (Bin l _ r) = path ds (if d then r else l); path _ Tip = -1; t, t' :: Tree Int; path :: [Bool] -> Tree Int -> Int }\nout § (show (path [True, True, True] t, path [False, True, False] t, path [False, False] t, path [True, False, True, True] t))\nout § (show (take 4 (foldr (:) [] t')))"],
    "defaults": "let { $x :: Int; $x = ⟦I⟧ }\nout § (sh [Just $x, Nothing] ++ sh [True, False] ++ shs [Left (1 :: Int), Right [True]] (sh (3 :: Int)) ++ sh ([] :: [Int]) ++ shs ([] :: [Int]) (sh (Just (Just False))))\n_ <- return (Left 1 :: Either Int Bool)\nout § (sh (sumUp [Just $x, Nothing, Just 2]) ++ sh (sumUp [True, False, True]) ++ sh (times 3 $x) ++ sh (times 0 (Just True)) ++ sh (plus True False) ++ sh (sumUp (map Just (⟦L⟧ :: [Int]))))\nlet { poly :: forall a. Num' a => Int -> a -> String; poly n x = if n <= 0 then sh x else poly (n - 1) (Just x) ++ sh (plus x zero) }\nout § (poly 3 $x)\nout § (poly 2 True)",
    "monoids": "let { l = (⟦L⟧ :: [Int]); t = foldr insertT Tip (l ++ [5, 2, 8]) }\nout § (show (mconcat (map MaxI l), foldMap (\\x -> [x, x]) t, sum t, product (fmap (`mod` 7) t), length t, elem 8 t, maximum t, foldl (flip (:)) [] t, null t, minimum (fmap negate t)))\nout § (show (fmap (foldr (:) []) (traverse (\\x -> if x > ⟦p I:⟧ then Nothing else Just (x * 2)) t)))\nr <- traverse (\\x -> do { out § (show x); ⟦a I:x⟧ }) t\nout § (show (foldr (:) [] r))\nout § (show (compare 1 2 <> compare 3 (3 :: Int), (comparing' snd <> comparing' fst) (1 :: Int, 'a') (2, 'a'), mempty :: String, sequenceA [Just 1, Just (2 :: Int)], sequence_ [Just 1, Nothing :: Maybe Int], (,) <$> [1, 2 :: Int] <*> \"ab\", concat <$> mapM (\\x -> [[x], [x + 1]]) [1 :: Int, 5]))",
    "records": "let { c = Cfg { cName = ⟦S⟧, cN = ⟦I⟧, cL = (⟦L⟧ :: [Int]) }; d = c { cN = cN c + 1, cL = 0 : cL c }; e = d { cName = 'x' : cName d }; o = Off { cName = \"o\" } }\nout § (show (d, o))\nout § (show (cN d, cL e, map cName [c, e, o], c == d, compare c d, c < o, c { cL = [] } == c))\nlet { f Cfg { cN = n, cL = (y : _) } | n > 0, even y = n | Just z <- lookup n [(1, 2)], let { w = z + y }, w > 2 = w; f Cfg {} = -1; f (Off n) = length n; f :: Cfg -> Int }\nout § (show (map f [c, d, e, o]))\nout § (show (cN (o { cName = \"p\" })))\nout § (show (o { cL = [1] }))\nr <- try (evaluate (Cfg { cName = \"m\", cN = error \"strict\", cL = [] }))\nout § (either (\\(ErrorCall m) -> takeWhile (/= '\\n') m) cName r)",
    "monads": ["let { $x :: Int; $x = ⟦I⟧; safe a b = if b == 0 then Left (\"div \" ++ show a) else Right (a `div` b); safe :: Int -> Int -> Either String Int }\nout § (show (do { a <- safe $x 3; b <- safe a (⟦p I:$x⟧); when (b > 5) (Left \"big\"); return (a - b) }))\nout § (show (mapM (safe 100) (⟦L⟧ :: [Int]), foldM (\\a y -> if y > 6 then Nothing else Just (a * 2 + y)) 1 (⟦L⟧ :: [Int]), zipWithM (\\a b -> [a, b]) [1, 2 :: Int] [3, 4], replicateM 2 \"ab\", do { Just y <- [Just 1, Nothing, Just (3 :: Int)]; [y, y * 10] }))\nout § (show [(a, b) | a <- [1 .. 4 :: Int], odd a, let { b = a * a }, b < 9 || $x > 0])\n"
               "let { counter = St (\\s -> (s, s + 1)); lab t = case t of { Tip -> return Tip; Bin l v r -> do { l' <- lab l; n <- counter; r' <- lab r; return (Bin l' (n, v) r') } }; counter :: St Int Int; lab :: Tree Int -> St Int (Tree (Int, Int)) }\nout § (show (foldr (:) [] (fst (runSt (lab (foldr insertT Tip (⟦L⟧ :: [Int]))) 10))))\nout § (show (evalE [(\"y\", $x)] (ELet \"z\" (EAdd (EVar \"y\") (EI 1)) (EMul (EVar \"z\") (EVar ⟦?\"z\"¦\"w\"⟧)))))",
               "r <- newIORef ⟦I⟧\nforM_ (zip [0 :: Int ..] (⟦L⟧ :: [Int])) (\\(i, $y) -> do { v <- readIORef r; unless (i == 2) (writeIORef r $! (v * 3 + $y)); ⟦;:$y⟧ })\nv <- readIORef r\nout § (show v)\nlet { loop i | i > (3 :: Int) = return i | otherwise = do { n <- atomicModifyIORef' r (\\s -> (s + i, s)); if n > ⟦p I:⟧ then loop (i + 2) else loop (i + 1) } }\nw <- loop 0\nv' <- readIORef r\nout § (show (w, v'))\nz <- (Right <$> evaluate (foldl' (\\a b -> if b == 3 then throw (E1 a) else a + b) v (⟦L⟧ :: [Int]))) `catches'` ()\nout § (show z)"],
    "laziness": ["let { $x :: Int; $x = ⟦I⟧; xs = [if i == 3 then error \"three\" else i * $x | i <- [1 .. 6]] :: [Int]; ys = map (`div` (2 - 2)) xs; m = foldr (\\(k, w) r -> Map.insert k w r) Map.empty (zip [1 ..] xs) :: Map.Map Int Int }\nout § (show (length xs, length ys, xs !! 1, take 2 xs, null ys))\nout § (show (Map.size m, Map.lookup 2 m, fst <$> Map.lookupMin m))\nout § (show (and [False, undefined], or (map (> $x) [$x, $x + 1, undefined]), zip [1 :: Int] (1 : undefined) == [(1, 1 :: Int)], snd (undefined, 3 :: Int), const 1 (undefined :: Int) :: Int))\nout § (show (Map.lookup 3 m))\nout § (show (foldl (\\_ y -> y) 0 xs))\nout § (show (foldl' (\\_ y -> y) 0 xs))",
                 "c <- newIORef (0 :: Int)\nlet { t s v = unsafePerformIO (do { modifyIORef c (+ 1); return (v + length (s :: String)) }) :: Int; a = t \"a\" ⟦I⟧; b = a + a; f y = let { z = t \"zz\" y } in if y > 0 then z * z else 0; g = let { h = t \"h\" 1 } in \\y -> y + h }\nn0 <- readIORef c\nout § (show (b, a, n0))\nn1 <- readIORef c\nout § (show (f 1, f 0, f 2, n1))\nn2 <- readIORef c\nout § (show (g 1 + g 2, n2))\nn3 <- readIORef c\nout § (show n3)\nlet { fibm = listArray (0, 60) [if i < 2 then i else fibm ! (i - 1) + fibm ! (i - 2) | i <- [0 .. 60]] :: Array Int Int }\nout § (show (fibm ! 60, bounds fibm))\nout § (show (fibm ! ⟦p I:⟧))"],
    "numbers": "let { $x, $y :: Int; $x = ⟦I⟧; $y = ⟦I⟧; i, j :: Integer; i = toInteger $x * toInteger $y; j = 2 ^ (70 :: Int) + toInteger $x }\nout § (show ($x |+| $y |+| 3, 7 - 2 |+| 1, subtract 1 $x, negate $x `mod` 5, (-7) `div` 2 :: Int, (-7) `quot` 2 :: Int, (-7) `mod` 2 :: Int, (-7) `rem` 2 :: Int, divMod (-7) (-2) :: (Int, Int)))\nout § (show (i, fromInteger i :: Int, j `div` 1000003, j ^ (3 :: Int) `mod` 1000000007, even j, fromIntegral j :: Int, lcm 4 6 :: Int, 2 ^^ (-2 :: Int) :: Double, j > 2 ^ (70 :: Int)))\nout § (show (shiftL $x 3, shiftR $y 2, complement $x, $x .|. 5, popCount $y, fromIntegral $x :: Word16, fromIntegral $y :: Int8, maxBound :: Word, (maxBound :: Int8) + 1, countLeadingZeros $x, testBit $y 3))\n"
               "out § (show (truncate (fromIntegral $x / 3 :: Double) :: Integer, round (1e15 / 7 :: Double) :: Int, sqrt 2 :: Double, pi :: Double, 1 / 0 :: Double, 0.1 + 0.2 :: Double, 1e7 :: Double, 12345678.9 :: Double, 0.05 :: Double, 5.0e-324 :: Double, 3 :: Float, 16777217 :: Float, realToFrac (0.1 :: Float) :: Double, fromIntegral $x :: Float))\nout § (show (read \"[1, -2,3]\" :: [Int], read \" ( 4 , \\\"q\\\\n\\\" ) \" :: (Int, String), reads \"12ab\" :: [(Int, String)], showsPrec 7 (-3 :: Int) \"\", show (Just (-2.5 :: Double)), show [Left 1, Right 'x' :: Either Int Char]))\nout § (show (read \"zz\" :: Int))",
    "guards": "let { $x :: Int; $x = ⟦I⟧; classify n | n < 0 = \"neg\" | Just s <- lookup n tbl = s | even n, n > big = \"even\" | n == k + 1 || n == k - 1 = \"near\" | otherwise = go n where { tbl = [(0, \"zero\"), (k, \"k\")]; k = ⟦p I:⟧; big = k * 2; go m | m > 9 = go (m `div` 10) ++ go (m `mod` 10) | otherwise = [intToDigit m] }; classify :: Int -> String }\nout § (show (map classify [0, 1, 2, -1, 1234, $x]))\nlet { run (a : b : r) | a == b = let { (s, t) = span (== a) r } in (a, 2 + length s) : run t; run (a : r) = (a, 1) : run r; run [] = []; run :: [Int] -> [(Int, Int)]; loc = let { y = 1; z = y + w; w = 2 } in z * y :: Int }\nout § (show (run (sort ((⟦L⟧ :: [Int]) ++ (⟦L⟧ :: [Int]) ++ [3, 3, 3])), loc))\n"
              "out § (case (⟦V⟧, $x) of { (VA n, m) | n == m -> \"same\" | n > m, m > 0 -> show n; (VB _ s@(ch : _), _) | isAlpha ch -> s; (VN (VA a) _, _) -> show a; (_, 0) -> \"0\"; _ -> \"other\" })\nout § (let { f 0 _ = \"a\"; f _ True = \"b\"; f 1 False = \"c\" ; f :: Int -> Bool -> String } in f ($x `mod` 3) ⟦p B:$x⟧)",
}
MORE["monads"][1] = MORE["monads"][1].replace(" `catches'` ()", " `catch` (\\(E1 a) -> return (Left a)) :: IO (Either Int Int)")
MORE["monoids"] = MORE["monoids"].replace("(comparing' snd <> comparing' fst)", "((\\a b -> compare (snd a) (snd b)) <> (\\a b -> compare (fst a) (fst b)))")
