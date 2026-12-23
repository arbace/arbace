{-# LANGUAGE ScopedTypeVariables, BangPatterns, RankNTypes, ExistentialQuantification #-}
-- made by test/core/diff/managed/gen.py: seeds 6 to 101
module Main (main) where
import Control.Exception
import Control.Monad
import Control.Monad.ST
import Data.Array
import Data.Bits
import Data.Char
import Data.Int
import Data.IORef
import Data.List
import qualified Data.Map as Map
import Data.STRef
import Data.Word
import System.IO.Unsafe
data V = VA Int | VB Int String | VN V V
newtype E1 = E1 Int deriving Show
newtype E2 = E2 String deriving Show
data Fuel = Fuel deriving Show
newtype Esc = Esc Int deriving Show
instance Exception E1
instance Exception E2
instance Exception Fuel
instance Exception Esc
type A = IORef (Array Int Int)
fuelR, linesR :: IORef Int
fuelR = unsafePerformIO (newIORef 0)
{-# NOINLINE fuelR #-}
linesR = unsafePerformIO (newIORef 0)
{-# NOINLINE linesR #-}
tick :: IO ()
tick = do { n <- readIORef fuelR; writeIORef fuelR $! (n - 1); when (n <= 0) (throwIO Fuel) }
showI :: Int -> String
showI = show
showF :: Double -> String
showF x = if isNaN x then "nan" else show x
showB :: Bool -> String
showB = show
showS' :: String -> String
showS' = show
showL :: [Int] -> String
showL = show
showV :: V -> String
showV (VA n) = "(A " ++ show n ++ ")"
showV (VB n s) = "(B " ++ show n ++ " " ++ show s ++ ")"
showV (VN l r) = "(N " ++ showV l ++ " " ++ showV r ++ ")"
out :: Int -> String -> IO ()
out k s = do { _ <- evaluate (length s); n <- readIORef linesR; writeIORef linesR $! n + 1; when (n < 120) (putStrLn (show k ++ " " ++ s)) }
cutL :: [Int] -> [Int]
cutL = take 9
cutS :: String -> String
cutS = take 24
cutV :: V -> V
cutV = go (4 :: Int) where { go n (VN l r) = if n == 0 then VA 0 else VN (go (n - 1) l) (go (n - 1) r); go _ (VB x s) = VB x (cutS s); go _ v = v }
ftoi :: Double -> Int
ftoi x = if x > -1e18 && x < 1e18 then truncate x else 0
itof :: Int -> Double
itof = fromIntegral
mkA :: [Int] -> IO A
mkA l = newIORef (listArray (0, length l - 1) l)
lenA :: A -> IO Int
lenA a = do { v <- readIORef a; return (rangeSize (bounds v)) }
rd :: A -> Int -> IO Int
rd a i = do { v <- readIORef a; evaluate (v ! i) }
wr :: A -> Int -> Int -> IO ()
wr a i x = do { v <- readIORef a; writeIORef a $! (v // [(i, x)]) }
name :: SomeException -> String
name e | Just (E1 n) <- fromException e = "E1 " ++ show n
       | Just (E2 s) <- fromException e = "E2 " ++ show s
       | Just Fuel <- fromException e = "Fuel"
       | Just (a :: ArithException) <- fromException e = show a
       | Just (ErrorCall s) <- fromException e = "error " ++ takeWhile (/= '\n') s
       | otherwise = "other"
anyOf :: SomeException -> Bool
anyOf e = case name e of { "Fuel" -> False; "other" -> False; _ -> True }
catchAny :: IO () -> IO () -> IO ()
catchAny b h = catchJust (\e -> if anyOf e then Just () else Nothing) b (\_ -> h)
escape :: Int -> IO a -> IO a -> IO a
escape k b v = b `catch` \e -> case e of { Esc j | j == k -> v; _ -> throwIO e }
program :: Int -> IO () -> IO ()
program k f = do { writeIORef fuelR 3000; writeIORef linesR 0; r <- try f; case r of { Right _ -> putStrLn (show k ++ " end"); Left e -> putStrLn (show k ++ " ended " ++ name e) } }
class Shape a where { area :: a -> Int; area _ = 7; twice :: a -> Int; twice x = area x * 2; {-# MINIMAL #-} }
newtype Sq = Sq Int
data Un = Un deriving (Eq, Ord, Show, Enum, Bounded)
data Rec = Rec { rx :: Int, ry :: Maybe Double } deriving (Eq, Ord, Show)
data Op = Int :+: Op | Nil Int deriving (Eq, Ord, Show)
infixr 5 :+:
instance Shape Sq where { area (Sq n) = n * n }
instance Shape Un
instance Shape a => Shape [a] where { area = sum . map area; twice l = length l }
instance (Shape a, Shape b) => Shape (a, b) where { area (a, b) = area a - twice b }
data Any = forall a. Shape a => Any a
newtype St s a = St { runSt :: s -> (a, s) }
instance Functor (St s) where { fmap = liftM }
instance Applicative (St s) where { pure a = St (\s -> (a, s)); mf <*> mx = do { f <- mf; x <- mx; return (f x) } }
instance Monad (St s) where { m >>= f = St (\s -> let { (a, t) = runSt m s } in runSt (f a) t) }
class Show' a where { sh :: a -> String; sh x = shs [x] ""; shs :: [a] -> ShowS; shs l r = concatMap sh l ++ r; {-# MINIMAL sh | shs #-} }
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

v1_6 :: IORef Int
v1_6 = unsafePerformIO (newIORef ((255 :: Int)))
{-# NOINLINE v1_6 #-}
v2_6 :: IORef Double
v2_6 = unsafePerformIO (newIORef ((-0.0 :: Double)))
{-# NOINLINE v2_6 #-}
f3_6 :: Int -> A -> IO Int
f3_6 p4 p5 = do { r1 <- newIORef (undefined :: Int); escape 1 (do { let { loopi6 :: Int -> IO (); loopi6 i6 = if i6 < 1 then do { tick;
    if (p4 == i6) then throwIO (E1 p4) else do { q4 <- readIORef v2_6;
    let { v7 :: Double; v7 = q4 };
    loopi6 (i6 + 1) } } else return () } in loopi6 0;
    q5 <- readIORef v1_6;
    writeIORef v1_6 (foldl (\(a9 :: Int) (x8 :: Int) -> ((max (7 :: Int) x8) `quot` (length [(255 :: Int), (5 :: Int)]))) q5 (map (\(x10 :: Int) -> p4) [(2147483648 :: Int)]));
    escape 6 (let { loopi11 :: Int -> IO (); loopi11 i11 = if i11 < 5 then do { tick;
    catch (do { out 6 (showS' ("q\"uo\\te" ++ "q\"uo\\te"));
    q8 <- readIORef v1_6;
    out 6 (showL (q8 : []));
    writeIORef v2_6 ((4611686018427387904.0 :: Double) - (4611686018427387904.0 :: Double));
    out 6 (showL ([(4611686018427387905 :: Int), (-4611686018427387904 :: Int), (10 :: Int)] ++ []));
    return () }) (\(E1 e12) -> do { let { v13 :: String; v13 = "q\"uo\\te" };
    return () });
    q9 <- readIORef v1_6;
    if (q9 /= p4) then do { writeIORef r1 ((p4 + (-9007199254740991 :: Int)));
    throwIO (Esc 1) } else do { catchAny (do { let { v14 :: [Int]; v14 = [(2 :: Int), (5 :: Int)] };
    q10 <- readIORef v1_6;
    wr p5 (-1 :: Int) q10;
    if ("q\"uo\\te" == "Zz9") then throwIO (Esc 6) else return ();
    wr p5 (2 :: Int) ((p4 .|. p4) .|. p4);
    return () }) (do { q11 <- readIORef v1_6;
    q12 <- readIORef v1_6;
    if (not (q11 <= q12)) then do { q13 <- readIORef v1_6;
    writeIORef r1 ((foldl (\(a17 :: Int) (x16 :: Int) -> (-2 :: Int)) q13 [(1 :: Int), (3 :: Int), (-3 :: Int), (-9223372036854775808 :: Int)]));
    throwIO (Esc 1) } else return ();
    return () });
    q14 <- readIORef v2_6;
    writeIORef v2_6 q14;
    loopi11 (i11 + 1) } } else return () } in loopi11 0) (return ());
    q15 <- readIORef v1_6;
    return $! q15 }) (readIORef r1) }
f18_6 :: Int -> String -> IO [Int]
f18_6 n19 p20 = do { tick;
    if (n19 <= (0 :: Int)) then do { q18 <- filterM (\(x21 :: Int) -> do { q17 <- readIORef v1_6;
    return (n19 <= q17) }) [];
    return q18 } else do { q19 <- f18_6 (n19 - (1 :: Int)) (cutS (p20 ++ p20));
    v22 <- evaluate (q19 :: [Int]);
    q20 <- readIORef v1_6;
    if (if (q20 <= n19) then True else (n19 == (9223372036854775807 :: Int))) then do { q21 <- readIORef v1_6;
    q22 <- readIORef v1_6;
    throwIO (E1 (q21 - q22)) } else do { q23 <- f18_6 (n19 - (1 :: Int)) (cutS (p20 ++ p20));
    return $! (cutL q23) } } }
p6 :: IO ()
p6 = do { catch (do { if True then do { q26 <- case (VA (3 :: Int)) of { VA m23 -> return (255 :: Int); VB m24 m25 -> do { q24 <- readIORef v1_6;
    return q24 }; VN m26 m27 -> do { q25 <- readIORef v1_6;
    return q25 } };
    throw (E1 q26) } else return ();
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { let { t = Bin (Bin Tip 1 t') 2 t; t' = fmap (+ ((-2 :: Int) - ((4294967298 :: Int) + (-9007199254740992 :: Int)))) t; path [] (Bin _ x _) = x; path (d : ds) (Bin l _ r) = path ds (if d then r else l); path _ Tip = -1; t, t' :: Tree Int; path :: [Bool] -> Tree Int -> Int };
    out 6 (show (path [True, True, True] t, path [False, True, False] t, path [False, False] t, path [True, False, True, True] t));
    out 6 (show (take 4 (foldr (:) [] t')));
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { q27 <- f18_6 (5 :: Int) "";
    q29 <- mapM (\(x28 :: Int) -> do { q28 <- readIORef v1_6;
    return (q28 + (0 :: Int)) }) q27;
    let { lazyL ~(x : xs) n = if n == 0 then [] else x : lazyL xs (n - 1); lazyL :: [Int] -> Int -> [Int] };
    out 6 (show (lazyL (1 : 2 : undefined) 2));
    out 6 (show (lazyL (q29 :: [Int]) 3));
    let { (a, b) | ((negate (10 :: Int)) > (length "xyz")) = (1, (-2 :: Int)) | otherwise = (b * 2, 4) :: (Int, Int) };
    out 6 (show (a, b));
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { q30 <- readIORef v1_6;
    q31 <- readIORef v1_6;
    q32 <- readIORef v1_6;
    q34 <- case (VN (VN (VA (-7 :: Int)) (VA (-7 :: Int))) (VN (VA (-9007199254740992 :: Int)) (VA (100 :: Int)))) of { VA m30 -> return [(-1 :: Int) | x35 <- [(0 :: Int), (-1 :: Int)]]; VB m31 m32 -> do { q33 <- readIORef v1_6;
    return [q33] }; VN m33 m34 -> return [(4611686018427387904 :: Int), (2147483646 :: Int), (1 :: Int)] };
    q35 <- f18_6 (2 :: Int) "Zz9";
    let { x29 :: Int; x29 = ((q30 `rem` q31) * q32); classify n | n < 0 = "neg" | Just s <- lookup n tbl = s | even n, n > big = "even" | n == k + 1 || n == k - 1 = "near" | otherwise = go n where { tbl = [(0, "zero"), (k, "k")]; k = ((7 :: Int) `quot` (10 :: Int)); big = k * 2; go m | m > 9 = go (m `div` 10) ++ go (m `mod` 10) | otherwise = [intToDigit m] }; classify :: Int -> String };
    out 6 (show (map classify [0, 1, 2, -1, 1234, x29]));
    let { run (a : b : r) | a == b = let { (s, t) = span (== a) r } in (a, 2 + length s) : run t; run (a : r) = (a, 1) : run r; run [] = []; run :: [Int] -> [(Int, Int)]; loc = let { y = 1; z = y + w; w = 2 } in z * y :: Int };
    out 6 (show (run (sort ((q34 :: [Int]) ++ (q35 :: [Int]) ++ [3, 3, 3])), loc));
    out 6 (case ((VN (VA (-3 :: Int)) (VN (VA (9007199254740991 :: Int)) (VA (-2147483648 :: Int)))), x29) of { (VA n, m) | n == m -> "same" | n > m, m > 0 -> show n; (VB _ s@(ch : _), _) | isAlpha ch -> s; (VN (VA a) _, _) -> show a; (_, 0) -> "0"; _ -> "other" });
    out 6 (let { f 0 _ = "a"; f _ True = "b"; f 1 False = "c" ; f :: Int -> Bool -> String } in f (x29 `mod` 3) ((x29 == (9007199254740992 :: Int)) || ((2147483647 :: Int) == (-7 :: Int))));
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { let { l = ((((0 :: Int) `quot` (5 :: Int)) : (reverse [(5 :: Int), (1 :: Int)])) :: [Int]); t = foldr insertT Tip (l ++ [5, 2, 8]) };
    out 6 (show (mconcat (map MaxI l), foldMap (\x -> [x, x]) t, sum t, product (fmap (`mod` 7) t), length t, elem 8 t, maximum t, foldl (flip (:)) [] t, null t, minimum (fmap negate t)));
    out 6 (show (fmap (foldr (:) []) (traverse (\x -> if x > (case (VB ((1 :: Int) `rem` (2 :: Int)) ("Zz9" ++ "tab\tnl\n")) of { VA m36 -> m36; VB m37 m38 -> (negate m37); VN m39 m40 -> (2147483647 :: Int) }) then Nothing else Just (x * 2)) t)));
    r <- traverse (\x -> do { out 6 (show x); (do { q36 <- readIORef v1_6;;
    q37 <- readIORef v1_6;;
    q38 <- mkA (replicate 1 q37);;
    f3_6 q36 q38 }) }) t;
    out 6 (show (foldr (:) [] r));
    out 6 (show (compare 1 2 <> compare 3 (3 :: Int), ((\a b -> compare (snd a) (snd b)) <> (\a b -> compare (fst a) (fst b))) (1 :: Int, 'a') (2, 'a'), mempty :: String, sequenceA [Just 1, Just (2 :: Int)], sequence_ [Just 1, Nothing :: Maybe Int], (,) <$> [1, 2 :: Int] <*> "ab", concat <$> mapM (\x -> [[x], [x + 1]]) [1 :: Int, 5]));
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { q39 <- readIORef v1_6;
    q40 <- readIORef v1_6;
    q41 <- readIORef v1_6;
    q42 <- mkA (replicate 3 q41);
    q43 <- rd q42 (0 :: Int);
    let { c = Cfg { cName = (case (VB (q39 * q40) ("q\"uo\\te" ++ "0")) of { VA m41 -> ("a" ++ "Zz9"); VB m42 m43 -> (m43 ++ "q\"uo\\te"); VN m44 m45 -> "a" }), cN = (q43 - (length "Zz9")), cL = ([(2147483647 :: Int), (-3 :: Int)] :: [Int]) }; d = c { cN = cN c + 1, cL = 0 : cL c }; e = d { cName = 'x' : cName d }; o = Off { cName = "o" } };
    out 6 (show (d, o));
    out 6 (show (cN d, cL e, map cName [c, e, o], c == d, compare c d, c < o, c { cL = [] } == c));
    let { f Cfg { cN = n, cL = (y : _) } | n > 0, even y = n | Just z <- lookup n [(1, 2)], let { w = z + y }, w > 2 = w; f Cfg {} = -1; f (Off n) = length n; f :: Cfg -> Int };
    out 6 (show (map f [c, d, e, o]));
    out 6 (show (cN (o { cName = "p" })));
    out 6 (show (o { cL = [1] }));
    r <- try (evaluate (Cfg { cName = "m", cN = error "strict", cL = [] }));
    out 6 (either (\(ErrorCall m) -> takeWhile (/= '\n') m) cName r);
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { q44 <- readIORef v1_6;
    out 6 (showI q44);
    return () }) (\e -> out 6 ("caught " ++ name e));
    catch (do { q45 <- readIORef v2_6;
    out 6 (showF q45);
    return () }) (\e -> out 6 ("caught " ++ name e));
    return () }

p45 :: IO ()
p45 = do { v1 <- newIORef ([(3 :: Int)] :: [Int]);
    let { f2 :: Int -> IO Bool;
f2 !p3 = return (("Zz9" ++ ("a" ++ "xyz")) == "tab\tnl\n") };
    let { f4 :: Int -> Int -> IO Int;
f4 n5 p6 = do { tick;
    if (n5 <= (0 :: Int)) then return (p6 * n5) else do { q3 <- readIORef v1;
    writeIORef v1 (cutL (filter (\(x8 :: Int) -> (n5 /= (ftoi (1e308 :: Double)))) (filter (\(x9 :: Int) -> ("tab\tnl\n" == "tab\tnl\n")) (q3 ++ [(0 :: Int), (0 :: Int), (2147483646 :: Int)]))));
    q4 <- mkA (replicate 4 (p6 - (2 :: Int)));
    let { v10 :: A; v10 = q4 };
    wr v10 (-1 :: Int) p6;
    f4 (n5 - (1 :: Int)) (p6 * p6) } } };
    catch (do { q6 <- if ((10 :: Int) == (9007199254740994 :: Int)) then do { q5 <- readIORef v1;
    return q5 } else return [];
    q8 <- mapM (\(x12 :: Int) -> do { q7 <- readIORef v1;
    return (foldl' (\(a14 :: Int) (x13 :: Int) -> x12) x12 q7) }) q6;
    q9 <- readIORef v1;
    r <- newIORef (((0 :: Int) `unsafeShiftR` 2) + (ftoi (5e-324 :: Double)));
    forM_ (zip [0 :: Int ..] (q8 :: [Int])) (\(i, y11) -> do { v <- readIORef r; unless (i == 2) (writeIORef r $! (v * 3 + y11)); (do { finally (do { let { v15 :: Int; v15 = y11 };;
    writeIORef v1 (cutL ((255 :: Int) : [(1 :: Int), (-2 :: Int), (255 :: Int)]));;
    writeIORef v1 $! [v15, v15];;
    return () }) (do { let { v16 :: Int; v16 = (9223372036854775807 :: Int) };;
    return () });;
    return () }) });
    v <- readIORef r;
    out 45 (show v);
    let { loop i | i > (3 :: Int) = return i | otherwise = do { n <- atomicModifyIORef' r (\s -> (s + i, s)); if n > (-7 :: Int) then loop (i + 2) else loop (i + 1) } };
    w <- loop 0;
    v' <- readIORef r;
    out 45 (show (w, v'));
    z <- (Right <$> evaluate (foldl' (\a b -> if b == 3 then throw (E1 a) else a + b) v (q9 :: [Int]))) `catch` (\(E1 a) -> return (Left a)) :: IO (Either Int Int);
    out 45 (show z);
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { let { x18 :: Int; x18 = (4294967296 :: Int); primes = sieve [2 ..]; sieve (p : r) = p : sieve [n | n <- r, n `mod` p /= 0]; sieve [] = []; collatz n = takeWhile (/= 1) (iterate (\k -> if even k then k `div` 2 else 3 * k + 1) n) ++ [1]; primes, collatz' :: [Int]; collatz' = collatz (abs x18 `mod` 97 + 1); sieve :: [Int] -> [Int]; collatz :: Int -> [Int] };
    out 45 (show (take 12 primes, takeWhile (< 30) (dropWhile (< 11) primes)));
    out 45 (show (length collatz', maximum collatz'));
    out 45 (show (take 5 (cycle ((map (\(x19 :: Int) -> ((2 :: Int) + x19)) [(-3 :: Int)]) :: [Int]))));
    out 45 (show (take 7 [x18, x18 + 3 ..], take 3 [x18, x18 - 1 ..], [1, 3 .. 10 :: Int], [10, 7 .. -5 :: Int], [5 .. 1 :: Int], ['a' .. 'e'], [1.0, 1.5 .. 3.2 :: Double]));
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { q10 <- f2 (5 :: Int);
    out 45 (showB q10);
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { let { x20 :: Int; x20 = (((1 :: Int) - (3 :: Int)) `shiftL` 5) };
    out 45 (sh [Just x20, Nothing] ++ sh [True, False] ++ shs [Left (1 :: Int), Right [True]] (sh (3 :: Int)) ++ sh ([] :: [Int]) ++ shs ([] :: [Int]) (sh (Just (Just False))));
    _ <- return (Left 1 :: Either Int Bool);
    out 45 (sh (sumUp [Just x20, Nothing, Just 2]) ++ sh (sumUp [True, False, True]) ++ sh (times 3 x20) ++ sh (times 0 (Just True)) ++ sh (plus True False) ++ sh (sumUp (map Just ((reverse [(-2147483648 :: Int)]) :: [Int]))));
    let { poly :: forall a. Num' a => Int -> a -> String; poly n x = if n <= 0 then sh x else poly (n - 1) (Just x) ++ sh (plus x zero) };
    out 45 (poly 3 x20);
    out 45 (poly 2 True);
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { q11 <- mkA (replicate 2 (4294967298 :: Int));
    q12 <- rd q11 (0 :: Int);
    let { x21 :: Int; x21 = ((100 :: Int) + q12); xs = [if i == 3 then error "three" else i * x21 | i <- [1 .. 6]] :: [Int]; ys = map (`div` (2 - 2)) xs; m = foldr (\(k, w) r -> Map.insert k w r) Map.empty (zip [1 ..] xs) :: Map.Map Int Int };
    out 45 (show (length xs, length ys, xs !! 1, take 2 xs, null ys));
    out 45 (show (Map.size m, Map.lookup 2 m, fst <$> Map.lookupMin m));
    out 45 (show (and [False, undefined], or (map (> x21) [x21, x21 + 1, undefined]), zip [1 :: Int] (1 : undefined) == [(1, 1 :: Int)], snd (undefined, 3 :: Int), const 1 (undefined :: Int) :: Int));
    out 45 (show (Map.lookup 3 m));
    out 45 (show (foldl (\_ y -> y) 0 xs));
    out 45 (show (foldl' (\_ y -> y) 0 xs));
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { q13 <- readIORef v1;
    let { x22 :: Int; x22 = (ftoi (1e-7 :: Double)) };
    out 45 (sh [Just x22, Nothing] ++ sh [True, False] ++ shs [Left (1 :: Int), Right [True]] (sh (3 :: Int)) ++ sh ([] :: [Int]) ++ shs ([] :: [Int]) (sh (Just (Just False))));
    _ <- return (Left 1 :: Either Int Bool);
    out 45 (sh (sumUp [Just x22, Nothing, Just 2]) ++ sh (sumUp [True, False, True]) ++ sh (times 3 x22) ++ sh (times 0 (Just True)) ++ sh (plus True False) ++ sh (sumUp (map Just ((reverse (filter (\(x23 :: Int) -> (x23 <= x23)) q13)) :: [Int]))));
    let { poly :: forall a. Num' a => Int -> a -> String; poly n x = if n <= 0 then sh x else poly (n - 1) (Just x) ++ sh (plus x zero) };
    out 45 (poly 3 x22);
    out 45 (poly 2 True);
    return () }) (\e -> out 45 ("caught " ++ name e));
    catch (do { q14 <- readIORef v1;
    out 45 (showL q14);
    return () }) (\e -> out 45 ("caught " ++ name e));
    return () }

p58 :: IO ()
p58 = do { let { v1 :: Double; v1 = (9007199254740993.0 :: Double) };
    v2 <- newIORef ((0.1 :: Double) :: Double);
    let { v3 :: Int; v3 = (4611686018427387903 :: Int) };
    let { f4 :: Int -> A -> IO Int;
f4 !p5 p6 = if (v3 /= (-7 :: Int)) then return p5 else do { writeIORef v2 (sqrt ((sqrt (0 / 0 :: Double)) + (itof (-9223372036854775807 :: Int))));
    if (False && False) then return $! (v3 + p5) else do { q2 <- lenA p6;
    return $! ((v3 * v3) - q2) } } };
    let { f7 :: [Int] -> Int -> IO [Int];
f7 l8 p9 = do { tick;
    case l8 of { [] -> return (if (v3 == (5 :: Int)) then [] else [(-9007199254740990 :: Int)]); (h10 : t11) -> do { q4 <- (\(x12 :: Int) -> return x12) p9;
    q5 <- f7 t11 q4;
    return $! (cutL ((((10 :: Int) `rem` (3 :: Int)) - ((255 :: Int) - (-2147483647 :: Int))) : q5)) } } } };
    catch (do { q6 <- readIORef v2;
    q7 <- readIORef v2;
    let { x13, y14 :: Int; x13 = (ftoi (q6 / q7)); y14 = (v3 .&. ((-9007199254740992 :: Int) `shiftL` 62)); i, j :: Integer; i = toInteger x13 * toInteger y14; j = 2 ^ (70 :: Int) + toInteger x13 };
    out 58 (show (x13 |+| y14 |+| 3, 7 - 2 |+| 1, subtract 1 x13, negate x13 `mod` 5, (-7) `div` 2 :: Int, (-7) `quot` 2 :: Int, (-7) `mod` 2 :: Int, (-7) `rem` 2 :: Int, divMod (-7) (-2) :: (Int, Int)));
    out 58 (show (i, fromInteger i :: Int, j `div` 1000003, j ^ (3 :: Int) `mod` 1000000007, even j, fromIntegral j :: Int, lcm 4 6 :: Int, 2 ^^ (-2 :: Int) :: Double, j > 2 ^ (70 :: Int)));
    out 58 (show (shiftL x13 3, shiftR y14 2, complement x13, x13 .|. 5, popCount y14, fromIntegral x13 :: Word16, fromIntegral y14 :: Int8, maxBound :: Word, (maxBound :: Int8) + 1, countLeadingZeros x13, testBit y14 3));
    out 58 (show (truncate (fromIntegral x13 / 3 :: Double) :: Integer, round (1e15 / 7 :: Double) :: Int, sqrt 2 :: Double, pi :: Double, 1 / 0 :: Double, 0.1 + 0.2 :: Double, 1e7 :: Double, 12345678.9 :: Double, 0.05 :: Double, 5.0e-324 :: Double, 3 :: Float, 16777217 :: Float, realToFrac (0.1 :: Float) :: Double, fromIntegral x13 :: Float));
    out 58 (show (read "[1, -2,3]" :: [Int], read " ( 4 , \"q\\n\" ) " :: (Int, String), reads "12ab" :: [(Int, String)], showsPrec 7 (-3 :: Int) "", show (Just (-2.5 :: Double)), show [Left 1, Right 'x' :: Either Int Char]));
    out 58 (show (read "zz" :: Int));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { let { l = ((v3 : [v3]) :: [Int]); t = foldr insertT Tip (l ++ [5, 2, 8]) };
    out 58 (show (mconcat (map MaxI l), foldMap (\x -> [x, x]) t, sum t, product (fmap (`mod` 7) t), length t, elem 8 t, maximum t, foldl (flip (:)) [] t, null t, minimum (fmap negate t)));
    out 58 (show (fmap (foldr (:) []) (traverse (\x -> if x > (-1 :: Int) then Nothing else Just (x * 2)) t)));
    r <- traverse (\x -> do { out 58 (show x); (do { q9 <- case (VN (VN (VA (-7 :: Int)) (VA (-7 :: Int))) (VN (VA (-2 :: Int)) (VA (9223372036854775807 :: Int)))) of { VA m16 -> do { q8 <- readIORef v2;;
    return (ftoi q8) }; VB m17 m18 -> return (foldl (\(a22 :: Int) (x21 :: Int) -> (1 :: Int)) v3 [(100 :: Int), (4294967295 :: Int)]); VN m19 m20 -> return x };;
    return $! q9 }) }) t;
    out 58 (show (foldr (:) [] r));
    out 58 (show (compare 1 2 <> compare 3 (3 :: Int), ((\a b -> compare (snd a) (snd b)) <> (\a b -> compare (fst a) (fst b))) (1 :: Int, 'a') (2, 'a'), mempty :: String, sequenceA [Just 1, Just (2 :: Int)], sequence_ [Just 1, Nothing :: Maybe Int], (,) <$> [1, 2 :: Int] <*> "ab", concat <$> mapM (\x -> [[x], [x + 1]]) [1 :: Int, 5]));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { c <- newIORef (0 :: Int);
    let { t s v = unsafePerformIO (do { modifyIORef c (+ 1); return (v + length (s :: String)) }) :: Int; a = t "a" (min (if True then v3 else v3) ((255 :: Int) - v3)); b = a + a; f y = let { z = t "zz" y } in if y > 0 then z * z else 0; g = let { h = t "h" 1 } in \y -> y + h };
    n0 <- readIORef c;
    out 58 (show (b, a, n0));
    n1 <- readIORef c;
    out 58 (show (f 1, f 0, f 2, n1));
    n2 <- readIORef c;
    out 58 (show (g 1 + g 2, n2));
    n3 <- readIORef c;
    out 58 (show n3);
    let { fibm = listArray (0, 60) [if i < 2 then i else fibm ! (i - 1) + fibm ! (i - 2) | i <- [0 .. 60]] :: Array Int Int };
    out 58 (show (fibm ! 60, bounds fibm));
    out 58 (show (fibm ! ((if ((9007199254740990 :: Int) < (-7 :: Int)) then (0 :: Int) else (0 :: Int)) .|. (case (VB (1 :: Int) "Zz9") of { VA m23 -> (-2 :: Int); VB m24 m25 -> m24; VN m26 m27 -> (9007199254740993 :: Int) }))));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { q10 <- mkA (replicate 3 v3);
    q11 <- f4 (3 :: Int) q10;
    let { x28 :: Int; x28 = q11; primes = sieve [2 ..]; sieve (p : r) = p : sieve [n | n <- r, n `mod` p /= 0]; sieve [] = []; collatz n = takeWhile (/= 1) (iterate (\k -> if even k then k `div` 2 else 3 * k + 1) n) ++ [1]; primes, collatz' :: [Int]; collatz' = collatz (abs x28 `mod` 97 + 1); sieve :: [Int] -> [Int]; collatz :: Int -> [Int] };
    out 58 (show (take 12 primes, takeWhile (< 30) (dropWhile (< 11) primes)));
    out 58 (show (length collatz', maximum collatz'));
    out 58 (show (take 5 (cycle ([(-1 :: Int), (-3 :: Int), (7 :: Int)] :: [Int]))));
    out 58 (show (take 7 [x28, x28 + 3 ..], take 3 [x28, x28 - 1 ..], [1, 3 .. 10 :: Int], [10, 7 .. -5 :: Int], [5 .. 1 :: Int], ['a' .. 'e'], [1.0, 1.5 .. 3.2 :: Double]));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { let { x29 :: Int; x29 = (length (reverse [(1 :: Int)])); f ~(a30, b31) n = if n > 3 then n else a30 + b31 * n; g (a30, b31) n = if n > (3 :: Int) then n else a30 + b31 * n; f, g :: (Int, Int) -> Int -> Int };
    out 58 (show (f undefined 5, f (x29, 2) 1, f (1, undefined) 9));
    out 58 (show (g (1, undefined) 9));
    let { (p, q) = if x29 > 0 then (x29, p + 1) else (q - 1, 5) :: (Int, Int); ~[r, s] = [p, q]; (u : _, !v) = ([p ..], q) };
    out 58 (show (p, q, r + s, u, v));
    let { [one, two] = take ((foldl' (\(a33 :: Int) (x32 :: Int) -> (x29 `div` x32)) (x29 `mod` x29) [x29 | x34 <- [(10 :: Int), (-2 :: Int), (5 :: Int), (100 :: Int)]]) `mod` 4) [x29 ..] };
    out 58 (show x29);
    out 58 (show (one + two));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { q14 <- case (VN (VN (VA (5 :: Int)) (VA (9007199254740992 :: Int))) (VA (9007199254740994 :: Int))) of { VA m37 -> do { q12 <- f7 [] v3;
    return q12 }; VB m38 m39 -> do { q13 <- f7 [(-1 :: Int)] v3;
    return q13 }; VN m40 m41 -> return [(1 :: Int), (5 :: Int)] };
    q16 <- filterM (\(x44 :: Int) -> do { q15 <- readIORef v2;
    return (q15 /= v1) }) (map (\(x45 :: Int) -> (-1 :: Int)) [(255 :: Int), (7 :: Int)]);
    let { x35 :: Int; x35 = (if (not (v3 < v3)) then v3 else v3); safe a b = if b == 0 then Left ("div " ++ show a) else Right (a `div` b); safe :: Int -> Int -> Either String Int };
    out 58 (show (do { a <- safe x35 3; b <- safe a ((xor (x35 * (-2147483650 :: Int)) (7 :: Int))); when (b > 5) (Left "big"); return (a - b) }));
    out 58 (show (mapM (safe 100) (q14 :: [Int]), foldM (\a y -> if y > 6 then Nothing else Just (a * 2 + y)) 1 ((filter (\(x42 :: Int) -> (if (v3 > v3) then (x42 == v3) else ((0 :: Int) < v3))) (filter (\(x43 :: Int) -> (v3 < v3)) [(5 :: Int), (2147483649 :: Int), (3 :: Int)])) :: [Int]), zipWithM (\a b -> [a, b]) [1, 2 :: Int] [3, 4], replicateM 2 "ab", do { Just y <- [Just 1, Nothing, Just (3 :: Int)]; [y, y * 10] }));
    out 58 (show [(a, b) | a <- [1 .. 4 :: Int], odd a, let { b = a * a }, b < 9 || x35 > 0]);
    let { counter = St (\s -> (s, s + 1)); lab t = case t of { Tip -> return Tip; Bin l v r -> do { l' <- lab l; n <- counter; r' <- lab r; return (Bin l' (n, v) r') } }; counter :: St Int Int; lab :: Tree Int -> St Int (Tree (Int, Int)) };
    out 58 (show (foldr (:) [] (fst (runSt (lab (foldr insertT Tip (q16 :: [Int]))) 10))));
    out 58 (show (evalE [("y", x35)] (ELet "z" (EAdd (EVar "y") (EI 1)) (EMul (EVar "z") (EVar "z")))));
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { out 58 (showF v1);
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { q17 <- readIORef v2;
    out 58 (showF q17);
    return () }) (\e -> out 58 ("caught " ++ name e));
    catch (do { out 58 (showI v3);
    return () }) (\e -> out 58 ("caught " ++ name e));
    return () }

v1_101 :: Int
v1_101 = (1 :: Int)
f2_101 :: Int -> Double -> IO Int
f2_101 n3 p4 = do { tick;
    if (n3 <= (0 :: Int)) then return (v1_101 + v1_101) else do { q2 <- f2_101 (n3 - (2 :: Int)) ((-0.0 :: Double) - p4);
    let { v5 :: Int; v5 = q2 };
    let { v11 :: Double; v11 = ((case (if (v1_101 < v1_101) then (VA (3 :: Int)) else (VA (100 :: Int))) of { VA m6 -> p4; VB m7 m8 -> (2.5 :: Double); VN m9 m10 -> (9007199254740993.0 :: Double) }) - (p4 * (-1.5 :: Double))) };
    f2_101 (n3 - (2 :: Int)) (sqrt (-0.0 :: Double)) } }
p101 :: IO ()
p101 = do { let { v12 :: Int; v12 = ((if (v1_101 <= (-7 :: Int)) then (length "") else (v1_101 + v1_101)) * ((min v1_101 v1_101) * v1_101)) };
    catch (do { q5 <- mapM (\(x13 :: Int) -> do { q3 <- mkA (replicate 1 (4611686018427387904 :: Int));
    q4 <- rd q3 (5 :: Int);
    return q4 }) ([] ++ [(-7 :: Int), (4611686018427387906 :: Int)]);
    let { l = (q5 :: [Int]); t = foldr insertT Tip (l ++ [5, 2, 8]) };
    out 101 (show (mconcat (map MaxI l), foldMap (\x -> [x, x]) t, sum t, product (fmap (`mod` 7) t), length t, elem 8 t, maximum t, foldl (flip (:)) [] t, null t, minimum (fmap negate t)));
    out 101 (show (fmap (foldr (:) []) (traverse (\x -> if x > (9007199254740991 :: Int) then Nothing else Just (x * 2)) t)));
    r <- traverse (\x -> do { out 101 (show x); (return $! v12) }) t;
    out 101 (show (foldr (:) [] r));
    out 101 (show (compare 1 2 <> compare 3 (3 :: Int), ((\a b -> compare (snd a) (snd b)) <> (\a b -> compare (fst a) (fst b))) (1 :: Int, 'a') (2, 'a'), mempty :: String, sequenceA [Just 1, Just (2 :: Int)], sequence_ [Just 1, Nothing :: Maybe Int], (,) <$> [1, 2 :: Int] <*> "ab", concat <$> mapM (\x -> [[x], [x + 1]]) [1 :: Int, 5]));
    return () }) (\e -> out 101 ("caught " ++ name e));
    catch (do { let { tri = scanl1 (+) [1 :: Int ..]; pas = iterate (\r -> zipWith (+) (0 : r) (r ++ [0])) [1 :: Int]; ham = 1 : merge (map (2 *) ham) (map (3 *) ham); merge a@(x : xs) b@(y : ys) = case compare x y of { LT -> x : merge xs b; EQ -> x : merge xs ys; GT -> y : merge a ys }; merge _ _ = []; ham :: [Int]; merge :: [Int] -> [Int] -> [Int] };
    out 101 (show (tri !! 40, pas !! 6, take 15 ham));
    out 101 (show (zip3 [1 :: Int ..] "abc" (((v1_101 + v12) : [(5 :: Int), (-9007199254740990 :: Int), (-4611686018427387903 :: Int), (1 :: Int)]) :: [Int]), lookup (((v12 - v12) + (if (v1_101 <= v1_101) then v12 else v12)) `mod` 50) (zip [0 ..] tri), elem 8 ham, (fst . head . filter ((> 100) . snd)) (zip [0 :: Int ..] tri)));
    out 101 (show (foldr (\x k n -> if x > n then n else k (n - x)) id ham (100 :: Int)));
    return () }) (\e -> out 101 ("caught " ++ name e));
    catch (do { q6 <- f2_101 (0 :: Int) (-1.5 :: Double);
    let { x14, y15 :: Int; x14 = (((0 :: Int) `mod` (2 :: Int)) `quot` (v12 `div` (3 :: Int))); y15 = (q6 .|. (max v1_101 v1_101)); i, j :: Integer; i = toInteger x14 * toInteger y15; j = 2 ^ (70 :: Int) + toInteger x14 };
    out 101 (show (x14 |+| y15 |+| 3, 7 - 2 |+| 1, subtract 1 x14, negate x14 `mod` 5, (-7) `div` 2 :: Int, (-7) `quot` 2 :: Int, (-7) `mod` 2 :: Int, (-7) `rem` 2 :: Int, divMod (-7) (-2) :: (Int, Int)));
    out 101 (show (i, fromInteger i :: Int, j `div` 1000003, j ^ (3 :: Int) `mod` 1000000007, even j, fromIntegral j :: Int, lcm 4 6 :: Int, 2 ^^ (-2 :: Int) :: Double, j > 2 ^ (70 :: Int)));
    out 101 (show (shiftL x14 3, shiftR y15 2, complement x14, x14 .|. 5, popCount y15, fromIntegral x14 :: Word16, fromIntegral y15 :: Int8, maxBound :: Word, (maxBound :: Int8) + 1, countLeadingZeros x14, testBit y15 3));
    out 101 (show (truncate (fromIntegral x14 / 3 :: Double) :: Integer, round (1e15 / 7 :: Double) :: Int, sqrt 2 :: Double, pi :: Double, 1 / 0 :: Double, 0.1 + 0.2 :: Double, 1e7 :: Double, 12345678.9 :: Double, 0.05 :: Double, 5.0e-324 :: Double, 3 :: Float, 16777217 :: Float, realToFrac (0.1 :: Float) :: Double, fromIntegral x14 :: Float));
    out 101 (show (read "[1, -2,3]" :: [Int], read " ( 4 , \"q\\n\" ) " :: (Int, String), reads "12ab" :: [(Int, String)], showsPrec 7 (-3 :: Int) "", show (Just (-2.5 :: Double)), show [Left 1, Right 'x' :: Either Int Char]));
    out 101 (show (read "zz" :: Int));
    return () }) (\e -> out 101 ("caught " ++ name e));
    catch (do { q7 <- f2_101 (0 :: Int) ((0 / 0 :: Double) + (0.0 :: Double));
    out 101 (showI q7);
    return () }) (\e -> out 101 ("caught " ++ name e));
    catch (do { out 101 (showI v12);
    return () }) (\e -> out 101 ("caught " ++ name e));
    catch (do { out 101 (showI v1_101);
    return () }) (\e -> out 101 ("caught " ++ name e));
    return () }

main :: IO ()
main = do { program 6 p6; program 45 p45; program 58 p58; program 101 p101 }
