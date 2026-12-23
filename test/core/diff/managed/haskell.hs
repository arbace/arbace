{-# LANGUAGE ScopedTypeVariables, BangPatterns, RankNTypes, ExistentialQuantification #-}
-- made by test/core/diff/managed/gen.py: seeds 1 to 229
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
v1_1 :: IORef Int
v1_1 = unsafePerformIO (newIORef ((-1 :: Int)))
{-# NOINLINE v1_1 #-}
v2_1 :: IORef String
v2_1 = unsafePerformIO (newIORef ("Zz9"))
{-# NOINLINE v2_1 #-}
v3_1 :: IORef String
v3_1 = unsafePerformIO (newIORef (unsafePerformIO (do { q1 <- readIORef v2_1;
    return q1 })))
{-# NOINLINE v3_1 #-}
f4_1 :: IO Int
f4_1  = do { out 1 (showL [(10 :: Int)]);
    q4 <- readIORef v1_1;
    q5 <- readIORef v1_1;
    q6 <- (\(x8 :: Int) -> do { q3 <- readIORef v1_1;
    return (x8 + q3) }) (q4 + q5);
    q7 <- readIORef v1_1;
    q8 <- readIORef v1_1;
    out 1 (showI (q6 - ((q7 - (2 :: Int)) - (foldl (\(a10 :: Int) (x9 :: Int) -> x9) q8 []))));
    q14 <- try (do { q9 <- readIORef v1_1;
    q10 <- readIORef v1_1;
    q11 <- readIORef v1_1;
    v11 <- evaluate ([q9, q10, q11] :: [Int]);
    return () });
    case q14 of { Right () -> return (); Left (E2 e12) -> do { q12 <- mkA (replicate 2 (-3 :: Int));
    q13 <- rd q12 (0 :: Int);
    out 1 (showI q13);
    return () } };
    return $! (0 :: Int) }
p1 :: IO ()
p1 = do { catch (do { q15 <- readIORef v1_1;
    when ((q15 <= (-2147483649 :: Int))) (do { q19 <- if ((1e-7 :: Double) /= (3.0 :: Double)) then do { q17 <- case (VB (100 :: Int) "0") of { VA m13 -> do { q16 <- readIORef v3_1;
    return q16 }; VB m14 m15 -> return m15; VN m16 m17 -> return "xyz" };
    return q17 } else do { q18 <- readIORef v2_1;
    return (q18 ++ "Zz9") };
    q20 <- readIORef v3_1;
    q21 <- readIORef v2_1;
    q22 <- readIORef v1_1;
    out 1 (showS' (q19 ++ ((q20 ++ q21) ++ (show q22))));
    return () });
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q23 <- readIORef v1_1;
    let { a18, b19 :: Double; a18 = (itof (xor q23 (2147483649 :: Int))); b19 = (9007199254740993.0 :: Double) };
    out 1 (show (isNaN a18, a18 == a18, a18 < b19, compare a18 b19, isNegativeZero b19, isInfinite a18));
    out 1 (show (max a18 b19 == a18, signum b19 == b19, floatDigits a18, properFraction 2.75 :: (Int, Double)));
    out 1 (show (round (2.5 :: Double) :: Int, round (-3.5 :: Double) :: Int, ceiling (0.1 :: Double) :: Int, floor (-0.5 :: Double) :: Int, truncate (1e10 :: Double) :: Int));
    out 1 (show (if isNaN a18 || isInfinite a18 then (0, 0) else decodeFloat a18));
    out 1 (show (if isNaN b19 then 0 else b19));
    out 1 (show (realToFrac b19 * (0 :: Float) == 0, fromIntegral (3 :: Int) / 2 :: Float));
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { catch (do { finally (do { flip mapM_ [0 .. 2] (\(i20 :: Int) -> do { tick;
    q26 <- f4_1;
    writeIORef v1_1 q26;
    return () });
    out 1 (showF (-1.5 :: Double));
    q27 <- readIORef v1_1;
    q29 <- foldM (\(a22 :: Int) (x21 :: Int) -> do { q28 <- readIORef v1_1;
    return (q28 + (4611686018427387904 :: Int)) }) (q27 `quot` (3 :: Int)) [(3 :: Int), (-7 :: Int)];
    writeIORef v1_1 $! q29;
    catch (do { q30 <- readIORef v1_1;
    v23 <- evaluate (q30 :: Int);
    q31 <- readIORef v1_1;
    writeIORef v3_1 $! (show q31);
    out 1 (showV (VN (VA (10 :: Int)) (VA (10 :: Int))));
    q32 <- readIORef v2_1;
    writeIORef v2_1 $! q32;
    return () }) (\(E2 e24) -> do { q33 <- readIORef v3_1;
    writeIORef v2_1 (cutS (q33 ++ "tab\tnl\n"));
    return () });
    return () }) (do { let { k25 :: Int -> IO Int;
k25 !x26 = do { q36 <- case (VN (VN (VA (7 :: Int)) (VA (4611686018427387903 :: Int))) (VB (5 :: Int) "xyz")) of { VA m27 -> return (negate x26); VB m28 m29 -> do { q35 <- readIORef v1_1;
    return (m28 + q35) }; VN m30 m31 -> return x26 };
    out 1 (showI q36);
    v32 <- evaluate (x26 :: Int);
    return $! (255 :: Int) } };
    return () });
    let { k33 :: Int -> IO Int;
k33 !x34 = do { bracket_ (return ()) (do { let { v37 :: Int; v37 = x34 };
    writeIORef v1_1 $! (min (255 :: Int) (2147483647 :: Int));
    return () }) (do { v35 <- newIORef ([] :: [Int]);
    writeIORef v35 (map (\(x36 :: Int) -> (1 :: Int)) [(-2 :: Int), (3 :: Int), (-7 :: Int), (7 :: Int)]);
    return () });
    let { k38 :: Int -> IO Int;
k38 !x39 = do { let { v40 :: String; v40 = "Zz9" };
    return (ftoi (sqrt (9007199254740993.0 :: Double))) } };
    return $! (ftoi ((-1 / 0 :: Double) - (0.1 :: Double))) } };
    catch (do { v41 <- newIORef ((ftoi (0.0 :: Double)) :: Int);
    q40 <- try (do { q39 <- readIORef v1_1;
    writeIORef v3_1 (show q39);
    let { v42 :: Double; v42 = (-0.0 :: Double) };
    return () });
    case q40 of { Right () -> return (); Left (E1 e43) -> do { writeIORef v41 (min e43 e43);
    return () } };
    return () }) (\(E1 e44) -> do { finally (do { q41 <- f4_1;
    out 1 (showI q41);
    out 1 (showI (ftoi (1e-7 :: Double)));
    return () }) (do { q42 <- readIORef v2_1;
    writeIORef v2_1 (cutS ("" ++ q42));
    return () });
    q45 <- case (VA (-1 :: Int)) of { VA m45 -> do { q43 <- readIORef v1_1;
    return q43 }; VB m46 m47 -> do { q44 <- readIORef v1_1;
    return q44 }; VN m48 m49 -> return e44 };
    when ((e44 <= q45)) (do { let { v50 :: Int; v50 = e44 };
    if (True || False) then do { q46 <- readIORef v2_1;
    throwIO (E2 q46) } else return ();
    return () });
    return () });
    q47 <- f4_1;
    q48 <- readIORef v1_1;
    q49 <- readIORef v3_1;
    q53 <- case (VB q48 q49) of { VA m51 -> do { q50 <- readIORef v1_1;
    return q50 }; VB m52 m53 -> do { q51 <- readIORef v1_1;
    return q51 }; VN m54 m55 -> do { q52 <- readIORef v1_1;
    return q52 } };
    v56 <- evaluate ((q47 + q53) :: Int);
    return () }) (\(E2 e57) -> do { q58 <- if True then do { q56 <- readIORef v1_1;
    return q56 } else do { q57 <- readIORef v1_1;
    return q57 };
    q59 <- (\(x58 :: Int) -> do { q55 <- foldM (\(a60 :: Int) (x59 :: Int) -> do { q54 <- readIORef v1_1;
    return q54 }) (2 :: Int) [(9223372036854775807 :: Int), (10 :: Int)];
    return q55 }) q58;
    v61 <- evaluate (q59 :: Int);
    q60 <- f4_1;
    let { v62 :: V; v62 = (VA q60) };
    return () });
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q61 <- f4_1;
    out 1 (showI q61);
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q65 <- readIORef v1_1;
    q66 <- readIORef v1_1;
    q67 <- readIORef v1_1;
    q68 <- readIORef v1_1;
    r <- try ((do { q62 <- readIORef v1_1;;
    writeIORef v1_1 $! (q62 `rem` (7 :: Int));;
    return () })) :: IO (Either ArithException ());
    out 1 (show r);
    a63 <- bracket (do { out 1 "acquire"; return 5 }) (\n -> out 1 ("release " ++ show n)) (\a63 -> (do { q64 <- if True then return a63 else do { q63 <- readIORef v1_1;;
    return q63 };;
    return (q64 + ((-9007199254740992 :: Int) - a63)) })) `catch` (\(E1 b64) -> (f4_1));
    out 1 (showI a63);
    (evaluate (length [((q65 .|. q66) + (q67 - q68)), a63 `div` 0]) >>= \n -> out 1 (show n)) `onException` out 1 "not here";
    ((throwIO (E1 1) `finally` throwIO (E2 "f")) `catch` \(E2 s) -> out 1 s) `catch` \(E1 n) -> out 1 (show n);
    _ <- evaluate (if a63 > 0 then a63 else error "neg");
    mask (\restore -> restore ((do { q69 <- readIORef v1_1;;
    q70 <- readIORef v2_1;;
    writeIORef v2_1 (cutS ((show q69) ++ ("tab\tnl\n" ++ q70)));;
    return () })) `onException` out 1 "masked");
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q71 <- f4_1;
    out 1 (showI q71);
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q72 <- readIORef v1_1;
    out 1 (showI q72);
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q73 <- readIORef v2_1;
    out 1 (showS' q73);
    return () }) (\e -> out 1 ("caught " ++ name e));
    catch (do { q74 <- readIORef v3_1;
    out 1 (showS' q74);
    return () }) (\e -> out 1 ("caught " ++ name e));
    return () }

v1_2 :: Int
v1_2 = (4294967298 :: Int)
v2_2 :: IORef Int
v2_2 = unsafePerformIO (newIORef (v1_2))
{-# NOINLINE v2_2 #-}
f3_2 :: Int -> Int -> (Int -> IO Int) -> IO [Int]
f3_2 !p4 p5 p6 = do { let { loopi7 :: Int -> IO (); loopi7 i7 = if i7 < 5 then do { tick;
    finally (do { let { v8 :: Bool; v8 = (v1_2 <= p5) };
    let { v9 :: [Int]; v9 = [(10 :: Int), (4294967298 :: Int)] };
    return () }) (do { let { v10 :: V; v10 = (VA (1 :: Int)) };
    if ((1e-7 :: Double) == (0.0 :: Double)) then throwIO (E2 ("0" ++ "q\"uo\\te")) else return ();
    return () });
    out 2 (showI (min (p5 `shiftR` 62) (negate v1_2)));
    return ();
    loopi7 (i7 + 1) } else return () } in loopi7 0;
    return [p4, p4, v1_2, (0 :: Int)] }
p2 :: IO ()
p2 = do { catch (do { q4 <- readIORef v2_2;
    q5 <- (\(x11 :: Int) -> return v1_2) q4;
    writeIORef v2_2 $! q5;
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { q7 <- if ((-9007199254740990 :: Int) <= (-9223372036854775806 :: Int)) then return True else do { q6 <- readIORef v2_2;
    return (v1_2 /= q6) };
    when (q7) (throw (E2 ("" ++ "0")));
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { finally (do { let { k12 :: Int -> IO Int;
k12 x13 = do { r8 <- newIORef (undefined :: Int); escape 8 (do { let { loopi14 :: Int -> IO (); loopi14 i14 = if i14 < 4 then do { tick;
    out 2 (showL (i14 : []));
    if ((-7 :: Int) == i14) then do { writeIORef r8 (v1_2);
    throwIO (Esc 8) } else loopi14 (i14 + 1) } else return () } in loopi14 0;
    return (foldl' (\(a16 :: Int) (x15 :: Int) -> (foldl (\(a18 :: Int) (x17 :: Int) -> (-2147483648 :: Int)) (5 :: Int) [(9223372036854775807 :: Int), (10 :: Int)])) (v1_2 - x13) (reverse [(-2 :: Int)])) }) (readIORef r8) } };
    q11 <- readIORef v2_2;
    q12 <- f3_2 v1_2 q11 (\(x19 :: Int) -> return x19);
    v20 <- newIORef (q12 :: [Int]);
    bracket_ (return ()) (do { when ((v1_2 <= (3 :: Int))) (do { q16 <- readIORef v2_2;
    throwIO (E1 q16) });
    q17 <- readIORef v20;
    writeIORef v20 $! q17;
    return () }) (do { q13 <- readIORef v2_2;
    out 2 (showV (VN (VN (VA (2147483649 :: Int)) (VA (9223372036854775806 :: Int))) (VA q13)));
    q14 <- k12 v1_2;
    q15 <- mkA [q14];
    let { v21 :: A; v21 = q15 };
    return () });
    return () }) (do { let { k22 :: Int -> IO Int;
k22 x23 = do { let { v24 :: [Int]; v24 = [] };
    let { v25 :: Int; v25 = v1_2 };
    q19 <- readIORef v2_2;
    q20 <- readIORef v2_2;
    q21 <- mkA (replicate 1 q20);
    q22 <- lenA q21;
    return ((x23 `mod` q19) * q22) } };
    q23 <- readIORef v2_2;
    q25 <- if ((-4611686018427387902 :: Int) <= q23) then return v1_2 else do { q24 <- readIORef v2_2;
    return q24 };
    out 2 (showI ((max (3 :: Int) (4611686018427387902 :: Int)) + q25));
    return () });
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { q26 <- readIORef v2_2;
    q28 <- f3_2 (foldl (\(a27 :: Int) (x26 :: Int) -> x26) q26 [(-2147483650 :: Int), (10 :: Int), (100 :: Int), (-4294967296 :: Int)]) (v1_2 + v1_2) (\(x28 :: Int) -> do { q27 <- readIORef v2_2;
    return $! (q27 - (10 :: Int)) });
    out 2 (showL q28);
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { q29 <- mkA (replicate 1 (5 :: Int));
    q30 <- rd q29 (0 :: Int);
    q31 <- readIORef v2_2;
    q32 <- f3_2 q30 ((255 :: Int) `mod` q31) (\(x29 :: Int) -> return $! (foldl (\(a31 :: Int) (x30 :: Int) -> (1 :: Int)) (-9223372036854775808 :: Int) []));
    out 2 (showL q32);
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { out 2 (showI v1_2);
    return () }) (\e -> out 2 ("caught " ++ name e));
    catch (do { q33 <- readIORef v2_2;
    out 2 (showI q33);
    return () }) (\e -> out 2 ("caught " ++ name e));
    return () }

p3 :: IO ()
p3 = do { let { v1 :: Double; v1 = (0 / 0 :: Double) };
    let { f2 :: Int -> Int -> IO [Int];
f2 !p3 p4 = do { q2 <- (\(x5 :: Int) -> return (length [(3 :: Int), (-2 :: Int)])) (p4 * p4);
    out 3 (showI q2);
    q3 <- (\(x6 :: Int) -> return p3) p3;
    let { v7 :: Int; v7 = (max ((255 :: Int) `mod` (2 :: Int)) q3) };
    v9 <- evaluate ((map (\(x8 :: Int) -> (negate p3)) [(2147483649 :: Int), (-7 :: Int)]) :: [Int]);
    v15 <- evaluate ((cutS ((case (VN (VA (-2 :: Int)) (VA (255 :: Int))) of { VA m10 -> "tab\tnl\n"; VB m11 m12 -> m12; VN m13 m14 -> "tab\tnl\n" }) ++ (show v7))) :: String);
    return (cutL ((p3 : [(4611686018427387906 :: Int), (2147483647 :: Int), (-2147483646 :: Int), (5 :: Int)]) ++ (p4 : [(5 :: Int)]))) } };
    catch (do { let { a16, b17 :: Double; a16 = (sqrt (v1 - v1)); b17 = v1 };
    out 3 (show (isNaN a16, a16 == a16, a16 < b17, compare a16 b17, isNegativeZero b17, isInfinite a16));
    out 3 (show (max a16 b17 == a16, signum b17 == b17, floatDigits a16, properFraction 2.75 :: (Int, Double)));
    out 3 (show (round (2.5 :: Double) :: Int, round (-3.5 :: Double) :: Int, ceiling (0.1 :: Double) :: Int, floor (-0.5 :: Double) :: Int, truncate (1e10 :: Double) :: Int));
    out 3 (show (if isNaN a16 || isInfinite a16 then (0, 0) else decodeFloat a16));
    out 3 (show (if isNaN b17 then 0 else b17));
    out 3 (show (realToFrac b17 * (0 :: Float) == 0, fromIntegral (3 :: Int) / 2 :: Float));
    return () }) (\e -> out 3 ("caught " ++ name e));
    catch (do { out 3 (showI (-1 :: Int));
    return () }) (\e -> out 3 ("caught " ++ name e));
    catch (do { let { get' = St (\s -> (s, s)); put' s = St (\_ -> ((), s)); step :: Int -> St Int Int; step a18 = do { s <- get'; when (s > (negate (100 :: Int))) (put' (s - a18)); put' (s + (7 :: Int)); t <- get'; return (t * a18) } };
    out 3 (show (runSt (mapM step (filter (\(x19 :: Int) -> (v1 /= v1)) (if ((100 :: Int) == (-9007199254740994 :: Int)) then [(9223372036854775807 :: Int), (3 :: Int)] else [(0 :: Int)]))) (5 :: Int)));
    out 3 (show (runST (do { r <- newSTRef (0 :: Int); forM_ [1 .. 5] (\a18 -> modifySTRef r (+ a18)); readSTRef r })));
    return () }) (\e -> out 3 ("caught " ++ name e));
    catch (do { out 3 (showF v1);
    return () }) (\e -> out 3 ("caught " ++ name e));
    return () }

p14 :: IO ()
p14 = do { v1 <- newIORef ([] :: [Int]);
    let { f2 :: Int -> A -> IO Int;
f2 p3 p4 = do { q2 <- readIORef v1;
    let { v6 :: [Int]; v6 = (filter (\(x5 :: Int) -> ((0 / 0 :: Double) == (-1.5 :: Double))) q2) };
    let { k7 :: Int -> IO Int;
k7 x8 = do { r3 <- newIORef (undefined :: Int); escape 3 (do { catch (do { out 14 (showV (VN (VA (-4294967298 :: Int)) (VA (1 :: Int))));
    if (((-3 :: Int) <= p3) || (x8 /= p3)) then do { writeIORef r3 (p3);
    throwIO (Esc 3) } else return ();
    return () }) (\(E1 e9) -> do { when (((p3 <= (7 :: Int)) || True)) (do { writeIORef r3 ((x8 + p3));
    throwIO (Esc 3) });
    q4 <- (\(x10 :: Int) -> return $! p3) p3;
    q5 <- lenA p4;
    wr p4 (q4 `mod` q5) ((xor x8 e9) + (case (VA (-7 :: Int)) of { VA m11 -> e9; VB m12 m13 -> (3 :: Int); VN m14 m15 -> x8 }));
    return () });
    return ((x8 `div` p3) + ((-4294967296 :: Int) + x8)) }) (readIORef r3) } };
    wr p4 (-1 :: Int) ((min p3 (-9223372036854775808 :: Int)) .&. (case (VB p3 "q\"uo\\te") of { VA m16 -> p3; VB m17 m18 -> p3; VN m19 m20 -> p3 }));
    return $! (ftoi (itof p3)) } };
    catch (do { q6 <- readIORef v1;
    q7 <- readIORef v1;
    writeIORef v1 $! (cutL ((filter (\(x21 :: Int) -> ((1e21 :: Double) /= (0.0 :: Double))) ((-4294967298 :: Int) : q6)) ++ (map (\(x22 :: Int) -> (x22 `shiftL` 40)) (q7 ++ [(-2147483649 :: Int), (7 :: Int), (-1 :: Int)]))));
    return () }) (\e -> out 14 ("caught " ++ name e));
    catch (do { let { loopi23 :: Int -> IO (); loopi23 i23 = if i23 < 1 then do { tick;
    q12 <- if ((1 :: Int) < i23) then do { q10 <- readIORef v1;
    return q10 } else do { q11 <- readIORef v1;
    return q11 };
    writeIORef v1 (cutL ((100 :: Int) : (filter (\(x24 :: Int) -> ((1e308 :: Double) == (-0.0 :: Double))) q12)));
    let { loopi25 :: Int -> IO (); loopi25 i25 = if i25 < 2 then do { tick;
    if (("Zz9" ++ "") == (show i25)) then do { q15 <- mkA (replicate 4 (i25 + i25));
    let { v26 :: A; v26 = q15 };
    q16 <- readIORef v1;
    writeIORef v1 (cutL (i23 : q16));
    return () } else do { q17 <- readIORef v1;
    v27 <- evaluate (q17 :: [Int]);
    if ((-1 / 0 :: Double) == (3.0 :: Double)) then throwIO (E1 (if ((0 :: Int) < i25) then i23 else (2 :: Int))) else return ();
    v28 <- evaluate (i25 :: Int);
    return () };
    return ();
    loopi25 (i25 + 1) } else return () } in loopi25 0;
    loopi23 (i23 + 1) } else return () } in loopi23 0;
    return () }) (\e -> out 14 ("caught " ++ name e));
    catch (do { q18 <- mkA (replicate 3 (-3 :: Int));
    q19 <- f2 ((-7 :: Int) `rem` (-3 :: Int)) q18;
    out 14 (showI q19);
    return () }) (\e -> out 14 ("caught " ++ name e));
    catch (do { q20 <- readIORef v1;
    out 14 (showL q20);
    return () }) (\e -> out 14 ("caught " ++ name e));
    return () }

v1_76 :: IORef String
v1_76 = unsafePerformIO (newIORef ("tab\tnl\n"))
{-# NOINLINE v1_76 #-}
v2_76 :: Double
v2_76 = (0 / 0 :: Double)
v3_76 :: Double
v3_76 = v2_76
f4_76 :: Int -> Double -> Double -> IO Double
f4_76 n6 p7 !p8 = if (n6 <= (0 :: Int)) then return p7 else g5_76 (n6 - (1 :: Int)) ((p8 - p8) / ((1e-7 :: Double) - p8)) (1e-7 :: Double)
g5_76 :: Int -> Double -> Double -> IO Double
g5_76 n9 p10 !p11 = if (n9 <= (0 :: Int)) then return $! p11 else f4_76 (n9 - (1 :: Int)) (abs (negate v2_76)) (abs (abs p11))
p76 :: IO ()
p76 = do { catch (do { q3 <- f4_76 (7 :: Int) (if ((-4611686018427387902 :: Int) <= (2 :: Int)) then v3_76 else v3_76) (v2_76 / v3_76);
    out 76 (showF q3);
    return () }) (\e -> out 76 ("caught " ++ name e));
    catch (do { forM_ [0 .. 1] (\(i12 :: Int) -> do { tick;
    q6 <- mkA (replicate 2 i12);
    q7 <- rd q6 (0 :: Int);
    q8 <- readIORef v1_76;
    q9 <- readIORef v1_76;
    writeIORef v1_76 (cutS (show (case (VB q7 (q8 ++ q9)) of { VA m13 -> (min i12 i12); VB m14 m15 -> ((-3 :: Int) * m14); VN m16 m17 -> i12 })));
    q13 <- try (do { q10 <- readIORef v1_76;
    v18 <- evaluate (q10 :: String);
    q11 <- readIORef v1_76;
    q12 <- readIORef v1_76;
    if (q11 == q12) then throwIO (E1 (i12 - i12)) else return ();
    let { v21 :: Int; v21 = (foldl' (\(a20 :: Int) (x19 :: Int) -> a20) i12 []) };
    return () });
    case q13 of { Right () -> return (); Left (E2 e22) -> do { catch (do { let { v23 :: V; v23 = (VA (5 :: Int)) };
    out 76 (showF (v2_76 + v2_76));
    let { v24 :: [Int]; v24 = [] };
    return () }) (\(E1 e25) -> do { let { v26 :: Int; v26 = i12 };
    return () });
    return () } };
    return () });
    return () }) (\e -> out 76 ("caught " ++ name e));
    catch (do { q14 <- f4_76 (3000 :: Int) (itof (7 :: Int)) ((123456789012345680.0 :: Double) - (0.5 :: Double));
    out 76 (showF q14);
    return () }) (\e -> out 76 ("caught " ++ name e));
    catch (do { q15 <- readIORef v1_76;
    out 76 (showS' q15);
    return () }) (\e -> out 76 ("caught " ++ name e));
    catch (do { out 76 (showF v2_76);
    return () }) (\e -> out 76 ("caught " ++ name e));
    catch (do { out 76 (showF v3_76);
    return () }) (\e -> out 76 ("caught " ++ name e));
    return () }

v1_122 :: Double
v1_122 = (123456789012345680.0 :: Double)
v2_122 :: IORef Int
v2_122 = unsafePerformIO (newIORef ((3 :: Int)))
{-# NOINLINE v2_122 #-}
v3_122 :: Int
v3_122 = unsafePerformIO (do { q1 <- readIORef v2_122;
    return q1 })
f4_122 :: [Int] -> Int -> IO Int
f4_122 l5 p6 = do { tick;
    case l5 of { [] -> do { q3 <- readIORef v2_122;
    return (q3 * v3_122) }; (h7 : t8) -> do { q4 <- readIORef v2_122;
    f4_122 t8 (foldl (\(a10 :: Int) (x9 :: Int) -> a10) q4 [(9007199254740990 :: Int), (-2 :: Int)]) } } }
p122 :: IO ()
p122 = do { catch (do { escape 5 (forM_ [0 .. 0] (\(i13 :: Int) -> do { tick;
    q7 <- readIORef v2_122;
    writeIORef v2_122 $! (length (("0" ++ "q\"uo\\te") ++ (if (i13 > q7) then "Zz9" else "0")));
    q8 <- f4_122 [] v3_122;
    v14 <- evaluate (q8 :: Int);
    if (("0" ++ "tab\tnl\n") == ("Zz9" ++ "xyz")) then do { if (("q\"uo\\te" == "") || (v1_122 == (2.5 :: Double))) then do { q9 <- readIORef v2_122;
    writeIORef v2_122 $! (xor (100 :: Int) q9);
    return () } else do { when (((-4294967298 :: Int) < v3_122)) (throwIO (Esc 5));
    let { v15 :: Int; v15 = v14 };
    return () };
    return () } else return ();
    q10 <- (\(x18 :: Int) -> return v14) v3_122;
    out 122 (showI (foldl (\(a17 :: Int) (x16 :: Int) -> ((x16 `shiftL` 2) + (foldl (\(a23 :: Int) (x22 :: Int) -> (9007199254740991 :: Int)) a17 [(-9007199254740993 :: Int), (3 :: Int), (-3 :: Int), (9223372036854775807 :: Int)]))) ((foldl' (\(a21 :: Int) (x20 :: Int) -> v3_122) v14 [(100 :: Int), (10 :: Int), (-1 :: Int)]) .&. (v14 + v3_122)) (q10 : [v3_122 | x19 <- [(3 :: Int), (-3 :: Int)]])));
    return () })) (return ());
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q11 <- f4_122 [v3_122 | x24 <- [(5 :: Int), (7 :: Int), (-2147483647 :: Int), (-3 :: Int)]] ((1 :: Int) `mod` (3 :: Int));
    out 122 (showI q11);
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q14 <- if ((10 :: Int) > v3_122) then do { q12 <- readIORef v2_122;
    q13 <- readIORef v2_122;
    return (q12 > q13) } else return False;
    if q14 then do { q15 <- readIORef v2_122;
    q16 <- readIORef v2_122;
    throw (E1 (q15 - q16)) } else return ();
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q17 <- mkA (replicate 5 v3_122);
    q18 <- rd q17 (0 :: Int);
    let { a25, b26 :: [Int]; a25 = (q18 : [(-2 :: Int), (5 :: Int), (0 :: Int)]); b26 = ((filter (\(x27 :: Int) -> (x27 == v3_122)) [(1 :: Int), (-9007199254740992 :: Int), (2147483649 :: Int), (-9007199254740990 :: Int)]) ++ ([(-2 :: Int), (-9223372036854775807 :: Int), (-2147483648 :: Int)] ++ [(7 :: Int), (-1 :: Int)])) };
    out 122 (show (sort a25, nub (a25 ++ b26), zip a25 (cycle [1 :: Int, 2]), span (< 5) a25, partition even b26, group b26));
    out 122 (show (foldr (\x r -> if x > 100 then [x] else x : r) [] (a25 ++ [101, undefined])));
    out 122 (show (sortBy (\x y -> compare y x) a25, isPrefixOf a25 b26, lookup 3 (zip a25 b26), a25 \\ b26));
    out 122 (show (Map.toList (Map.fromListWith (+) [(x `mod` 3, x) | x <- a25 ++ b26])));
    out 122 (show (words "a  b c", unwords ["x", "y"], lines "p\nq\n", map toUpper "abz", ord 'a'));
    out 122 (show (maximum a25));
    out 122 (show (scanl (-) 1 b26, intercalate [0] [a25, b26], transpose [a25, b26]));
    out 122 (show (read (show a25) == a25));
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q19 <- readIORef v2_122;
    q21 <- (\(x30 :: Int) -> (\(x31 :: Int) -> do { q20 <- readIORef v2_122;
    return q20 }) v3_122) (v3_122 - v3_122);
    let { a28 :: Int; a28 = ((q19 `unsafeShiftR` 1) `shiftR` 62); b29 :: [Int]; b29 = [a28, undefined, throw (E1 a28), q21 `div` 0] };
    out 122 (show (length b29));
    out 122 (show (take 1 b29));
    out 122 (show (take 6 (iterate (\a28 -> a28) a28)));
    out 122 (show (fst (a28, error "never" :: Int)));
    out 122 (let { fibs = 0 : 1 : zipWith (+) fibs (drop 1 fibs) } in show (fibs !! 90 :: Int));
    out 122 (show (or (map (> a28) (a28 + 1 : b29))));
    out 122 (show (b29 !! 3));
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q22 <- readIORef v2_122;
    let { a32, b33 :: Double; a32 = (sqrt (itof q22)); b33 = ((v1_122 * (-1 / 0 :: Double)) * (v1_122 + v1_122)) };
    out 122 (show (isNaN a32, a32 == a32, a32 < b33, compare a32 b33, isNegativeZero b33, isInfinite a32));
    out 122 (show (max a32 b33 == a32, signum b33 == b33, floatDigits a32, properFraction 2.75 :: (Int, Double)));
    out 122 (show (round (2.5 :: Double) :: Int, round (-3.5 :: Double) :: Int, ceiling (0.1 :: Double) :: Int, floor (-0.5 :: Double) :: Int, truncate (1e10 :: Double) :: Int));
    out 122 (show (if isNaN a32 || isInfinite a32 then (0, 0) else decodeFloat a32));
    out 122 (show (if isNaN b33 then 0 else b33));
    out 122 (show (realToFrac b33 * (0 :: Float) == 0, fromIntegral (3 :: Int) / 2 :: Float));
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { out 122 (showF v1_122);
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { q23 <- readIORef v2_122;
    out 122 (showI q23);
    return () }) (\e -> out 122 ("caught " ++ name e));
    catch (do { out 122 (showI v3_122);
    return () }) (\e -> out 122 ("caught " ++ name e));
    return () }

v1_124 :: Int
v1_124 = (5 :: Int)
f2_124 :: Int -> Double -> IO Int
f2_124 n3 p4 = do { r1 <- newIORef (undefined :: Int); escape 1 (do { tick;
    if (n3 <= (0 :: Int)) then return (length []) else do { finally (do { q2 <- try (do { if ("0" == "0") then do { writeIORef r1 ((ftoi p4));
    throwIO (Esc 1) } else return ();
    when (("0" == "q\"uo\\te")) (do { writeIORef r1 ((n3 .|. n3));
    throwIO (Esc 1) });
    let { v6 :: Int; v6 = n3 };
    let { v7 :: Int; v7 = (4611686018427387904 :: Int) };
    return () });
    case q2 of { Right () -> return (); Left (E1 e8) -> do { out 124 (showI ((case (VB (-9223372036854775808 :: Int) "xyz") of { VA m9 -> (2 :: Int); VB m10 m11 -> m10; VN m12 m13 -> (4294967294 :: Int) }) - (e8 - (-2147483648 :: Int))));
    let { v14 :: V; v14 = (VA (1 :: Int)) };
    return () } };
    q3 <- mkA (replicate 1 n3);
    q4 <- rd q3 (0 :: Int);
    out 124 (showL (q4 : [n3 | x15 <- [(10 :: Int), (3 :: Int), (4294967294 :: Int)]]));
    return () }) (do { bracket_ (return ()) (do { let { v16 :: Int; v16 = n3 };
    let { v17 :: Int; v17 = n3 };
    return () }) (do { when ((n3 /= n3)) (throwIO (E1 (7 :: Int)));
    out 124 (showB (n3 /= v1_124));
    return () });
    let { v18 :: Bool; v18 = (n3 /= v1_124) };
    return () });
    let { v20 :: (Int -> IO Int); v20 = (\(x19 :: Int) -> return ((x19 + n3) + (ftoi p4))) };
    q5 <- f2_124 (n3 - (2 :: Int)) (p4 - p4);
    return $! (xor q5 (n3 + v1_124)) } }) (readIORef r1) }
p124 :: IO ()
p124 = do { catch (do { when ((v1_124 <= (-3 :: Int))) (throw (E1 (v1_124 `quot` (3 :: Int))));
    return () }) (\e -> out 124 ("caught " ++ name e));
    catch (do { q6 <- mkA (replicate 4 v1_124);
    q7 <- rd q6 (0 :: Int);
    let { a21, b22 :: Integer; a21 = fromIntegral ((foldl' (\(a24 :: Int) (x23 :: Int) -> v1_124) (-1 :: Int) []) + v1_124) * 2 ^ (65 :: Int) + 1; b22 = fromIntegral (q7 * (ftoi (5e-324 :: Double))) };
    out 124 (show [a21 * b22, a21 - b22, a21 * a21, negate a21 `shiftR` 3, a21 .&. b22, xor a21 (negate b22), gcd a21 b22, abs b22, signum a21]);
    out 124 (show (fromInteger a21 :: Int, fromInteger b22 :: Word8, fromInteger a21 :: Double, compare a21 b22));
    out 124 (show (a21 `divMod` b22));
    out 124 (show (a21 `quotRem` (negate 7)));
    out 124 (show (fromIntegral b22 :: Int8, fromIntegral b22 :: Word, fromIntegral b22 * 3 :: Int32, popCount (fromIntegral b22 :: Int), testBit b22 5, (fromIntegral b22 :: Word16) `rotateL` 3));
    out 124 (show (minBound `div` (-1 :: Int)));
    return () }) (\e -> out 124 ("caught " ++ name e));
    catch (do { q8 <- mkA (replicate 1 v1_124);
    q9 <- rd q8 (0 :: Int);
    out 124 (showI q9);
    return () }) (\e -> out 124 ("caught " ++ name e));
    catch (do { q10 <- f2_124 (3 :: Int) (2.5 :: Double);
    out 124 (showI (xor (case (VN (VA (0 :: Int)) (VA (-4611686018427387906 :: Int))) of { VA m25 -> v1_124; VB m26 m27 -> v1_124; VN m28 m29 -> (5 :: Int) }) q10));
    return () }) (\e -> out 124 ("caught " ++ name e));
    catch (do { q11 <- f2_124 (2 :: Int) (9007199254740993.0 :: Double);
    q12 <- f2_124 (1 :: Int) (1e-7 :: Double);
    let { a30 :: Int; a30 = q11; b31 :: Int; b31 = q12 };
    out 124 (show ((a30 `seq` 1, b31) `seq` (2 :: Int)));
    out 124 (show (a30 `quot` b31 `seq` b31));
    let { g :: Int -> Int -> Int; g !x y = if x > 3 then x else y; h :: Int -> Int -> Int; h n !acc = if n <= 0 then acc else h (n - 1) (acc + n * (((4294967298 :: Int) + (255 :: Int)) + (foldl (\(a33 :: Int) (x32 :: Int) -> x32) (255 :: Int) [(-2147483648 :: Int)]))) };
    out 124 (show (g 5 undefined));
    out 124 (show (h 50 a30));
    out 124 (show ((undefined :: Int -> Int) `seq` ()));
    return () }) (\e -> out 124 ("caught " ++ name e));
    catch (do { out 124 (showI v1_124);
    return () }) (\e -> out 124 ("caught " ++ name e));
    return () }

v1_132 :: String
v1_132 = "a"
f2_132 :: Int -> IO Bool
f2_132 n3 = do { tick;
    if (n3 <= (0 :: Int)) then return ((1e21 :: Double) < (5e-324 :: Double)) else do { q2 <- f2_132 (n3 - (2 :: Int));
    v4 <- newIORef (q2 :: Bool);
    catchAny (do { out 132 (showI ((length v1_132) .|. (2 :: Int)));
    finally (do { v5 <- evaluate (n3 :: Int);
    v6 <- evaluate ((1e308 :: Double) :: Double);
    out 132 (showI (v5 `mod` n3));
    let { v7 :: [Int]; v7 = [] };
    return () }) (do { out 132 (showI ((n3 + n3) - (n3 + n3)));
    return () });
    return () }) (do { writeIORef v4 $! ((foldl' (\(a10 :: Int) (x9 :: Int) -> (255 :: Int)) n3 [(5 :: Int), (-7 :: Int)]) < n3);
    q3 <- mkA (replicate 5 (1 :: Int));
    q4 <- rd q3 (0 :: Int);
    out 132 (showI q4);
    return () });
    f2_132 (n3 - (1 :: Int)) } }
f11_132 :: Int -> A -> IO String
f11_132 !p12 p13 = return (cutS (((v1_132 ++ v1_132) ++ (v1_132 ++ v1_132)) ++ (v1_132 ++ (v1_132 ++ v1_132))))
p132 :: IO ()
p132 = do { catch (do { r <- try ((do { flip mapM_ [0 .. 0] (\(i16 :: Int) -> do { tick;;
    q8 <- (\(x17 :: Int) -> return $! i16) i16;;
    out 132 (showI q8);;
    return () });;
    return () })) :: IO (Either ArithException ());
    out 132 (show r);
    a14 <- bracket (do { out 132 "acquire"; return 5 }) (\n -> out 132 ("release " ++ show n)) (\a14 -> (return (length (map (\(x18 :: Int) -> (3 :: Int)) [(3 :: Int), (-9007199254740990 :: Int)])))) `catch` (\(E1 b15) -> ((\(x19 :: Int) -> return $! (b15 .|. b15)) (b15 `quot` (3 :: Int))));
    out 132 (showI a14);
    (evaluate (length [(((-9007199254740991 :: Int) - (3 :: Int)) + ((7 :: Int) + (4611686018427387904 :: Int))), a14 `div` 0]) >>= \n -> out 132 (show n)) `onException` out 132 "not here";
    ((throwIO (E1 1) `finally` throwIO (E2 "f")) `catch` \(E2 s) -> out 132 s) `catch` \(E1 n) -> out 132 (show n);
    _ <- evaluate (if a14 > 0 then a14 else error "neg");
    mask (\restore -> restore ((do { if ((ftoi (123456789012345680.0 :: Double)) <= ((0 :: Int) - (100 :: Int))) then do { v20 <- evaluate ("a" :: String);;
    return () } else do { q9 <- mkA (replicate 4 (1 :: Int));;
    q10 <- f11_132 (-2 :: Int) q9;;
    q12 <- case (VB ((-2 :: Int) `mod` (-9007199254740994 :: Int)) q10) of { VA m21 -> do { q11 <- (\(x26 :: Int) -> return x26) m21;;
    return q11 }; VB m22 m23 -> return (m22 + m22); VN m24 m25 -> return (10 :: Int) };;
    out 132 (showI q12);;
    if ((10 :: Int) <= (0 :: Int)) then throw (E2 (case (VB (-7 :: Int) "q\"uo\\te") of { VA m27 -> v1_132; VB m28 m29 -> "xyz"; VN m30 m31 -> v1_132 })) else return ();;
    return () };;
    return () })) `onException` out 132 "masked");
    return () }) (\e -> out 132 ("caught " ++ name e));
    catch (do { q13 <- mkA (replicate 4 (4294967297 :: Int));
    q14 <- rd q13 (0 :: Int);
    let { a32 :: Int; a32 = q14; b33 :: [Int]; b33 = [a32, undefined, throw (E1 a32), (if (False && ((5 :: Int) == (10 :: Int))) then ((-2 :: Int) - (-4294967295 :: Int)) else (min (-3 :: Int) (-9007199254740993 :: Int))) `div` 0] };
    out 132 (show (length b33));
    out 132 (show (take 1 b33));
    out 132 (show (take 6 (iterate (\a32 -> a32) a32)));
    out 132 (show (fst (a32, error "never" :: Int)));
    out 132 (let { fibs = 0 : 1 : zipWith (+) fibs (drop 1 fibs) } in show (fibs !! 90 :: Int));
    out 132 (show (or (map (> a32) (a32 + 1 : b33))));
    out 132 (show (b33 !! 2));
    return () }) (\e -> out 132 ("caught " ++ name e));
    catch (do { a34 <- newIORef (0 :: Int);
    let { f :: Int -> Int; f x | x > 100 = y | y == 3, even x = y + y | otherwise = y * x + z where { y = unsafePerformIO (do { modifyIORef a34 (+ 1); return (x + (if ((5 :: Int) /= (4611686018427387904 :: Int)) then (5 :: Int) else (min (-1 :: Int) (5 :: Int)))) }); z = y - x } };
    out 132 (show (f (ftoi (if ((1 :: Int) == (255 :: Int)) then (-0.0 :: Double) else (123456789012345680.0 :: Double)))));
    let { b35 = f 2 };
    out 132 (show [b35, b35, b35]);
    n <- readIORef a34;
    out 132 (show n);
    let { e = throw (E1 5) :: Int };
    r <- try (evaluate e);
    q <- try (evaluate (e + 1));
    out 132 (either (\(E1 n) -> show n) show r ++ either (\(E1 n) -> show n) show q);
    return () }) (\e -> out 132 ("caught " ++ name e));
    catch (do { q15 <- (\(x38 :: Int) -> return $! x38) (5 :: Int);
    let { a37 :: Int; a37 = (((2147483648 :: Int) `quot` (3 :: Int)) .|. q15) };
    out 132 (show [area (Sq a37), twice (Sq a37), area Un, twice Un, area [Sq 1, Sq a37], twice [[Un], []], area (Sq 2, [Un, Un])]);
    out 132 (show (sum [ twice s | Any s <- [Any (Sq a37), Any Un, Any [(Un, Sq 3)]] ]));
    out 132 (show (Rec { rx = negate a37, ry = Just (-1.5) }, a37 :+: 3 :+: Nil (-2), [minBound .. maxBound :: Un]));
    out 132 (show (compare (Rec a37 Nothing) (Rec a37 (Just 0)), (1 :+: Nil a37) < (1 :+: Nil 4), Left a37 == (Right True :: Either Int Bool)));
    let { depth :: forall b. Show b => Int -> b -> String; depth n x = if n <= 0 then show x else depth (n - 1) (x, n) };
    out 132 (depth 3 a37);
    return () }) (\e -> out 132 ("caught " ++ name e));
    catch (do { out 132 (showS' v1_132);
    return () }) (\e -> out 132 ("caught " ++ name e));
    return () }

v1_188 :: IORef [Int]
v1_188 = unsafePerformIO (newIORef ([(9223372036854775806 :: Int), (-1 :: Int)]))
{-# NOINLINE v1_188 #-}
f2_188 :: Int -> Int -> IO Bool
f2_188 p3 p4 = do { out 188 (showI (((p4 - p3) - (case (VN (VA (2 :: Int)) (VA (-9007199254740994 :: Int))) of { VA m5 -> m5; VB m6 m7 -> p3; VN m8 m9 -> p3 })) `shiftR` 40));
    return $! (p4 > p4) }
f10_188 :: Int -> Int -> Int -> IO [Int]
f10_188 !n11 !p12 p13 = do { tick;
    if (n11 <= (0 :: Int)) then do { q3 <- readIORef v1_188;
    return $! (filter (\(x14 :: Int) -> (n11 > (-9223372036854775808 :: Int))) q3) } else do { q4 <- mkA (replicate 2 n11);
    q5 <- rd q4 (0 :: Int);
    out 188 (showI q5);
    q6 <- f10_188 (n11 - (1 :: Int)) (n11 * p12) (p13 `quot` (3 :: Int));
    q7 <- readIORef v1_188;
    return (cutL (q6 ++ (filter (\(x16 :: Int) -> True) q7))) } }
f17_188 :: Int -> String -> IO Int
f17_188 p18 p19 = return p18
p188 :: IO ()
p188 = do { catch (do { q9 <- readIORef v1_188;
    writeIORef v1_188 $! q9;
    return () }) (\e -> out 188 ("caught " ++ name e));
    catch (do { let { get' = St (\s -> (s, s)); put' s = St (\_ -> ((), s)); step :: Int -> St Int Int; step a20 = do { s <- get'; when (s > (((5 :: Int) .&. (2147483646 :: Int)) + (length []))) (put' (s - a20)); put' (s + (length (show a20))); t <- get'; return (t * a20) } };
    out 188 (show (runSt (mapM step [(-2147483649 :: Int), (-1 :: Int), (0 :: Int)]) (-2147483649 :: Int)));
    out 188 (show (runST (do { r <- newSTRef (0 :: Int); forM_ [1 .. 5] (\a20 -> modifySTRef r (+ (ftoi ((1 / 0 :: Double) * (0.0 :: Double))))); readSTRef r })));
    return () }) (\e -> out 188 ("caught " ++ name e));
    catch (do { q10 <- (\(x31 :: Int) -> return x31) (2 :: Int);
    let { ev, od :: Int -> Int -> Int; ev n23 a21 | n23 <= 0 = a21 | (if True then ((0.5 :: Double) < (0 / 0 :: Double)) else ((5 :: Int) > n23)) = od (n23 - 1) ((n23 `rem` n23) - (a21 * a21)) | otherwise = od (n23 - 2) (a21 + 1); od n23 b22 = case n23 of { 0 -> b22; 1 -> b22; _ | n23 < 0 -> -1 | otherwise -> ev (n23 - 1) (case (VB ((-2 :: Int) + (-2 :: Int)) "xyz") of { VA m26 -> (m26 - b22); VB m27 m28 -> (xor b22 n23); VN m29 m30 -> (255 :: Int) }) } };
    out 188 (show (ev 10 (((2147483646 :: Int) + (-9223372036854775808 :: Int)) - q10)));
    let { comp = foldr (.) id [(+ 1), \a21 -> ((negate a21) + (a21 `div` (3 :: Int))), subtract 3] };
    out 188 (show (map comp ([(-9223372036854775808 :: Int)] ++ (filter (\(x37 :: Int) -> ((0 :: Int) == x37)) [(-1 :: Int), (4611686018427387906 :: Int)]))));
    return () }) (\e -> out 188 ("caught " ++ name e));
    catch (do { q11 <- readIORef v1_188;
    out 188 (showL q11);
    return () }) (\e -> out 188 ("caught " ++ name e));
    return () }

v1_229 :: Int
v1_229 = (9223372036854775806 :: Int)
v2_229 :: Int
v2_229 = v1_229
f3_229 :: Int -> Int -> IO Int
f3_229 n5 !p6 = if (n5 <= (0 :: Int)) then return p6 else do { q2 <- mkA (replicate 5 v1_229);
    q3 <- rd q2 (0 :: Int);
    g4_229 (n5 - (1 :: Int)) q3 }
g4_229 :: Int -> Int -> IO Int
g4_229 n7 p8 = if (n7 <= (0 :: Int)) then return p8 else f3_229 (n7 - (1 :: Int)) n7
p229 :: IO ()
p229 = do { catch (do { q5 <- (\(x11 :: Int) -> return (foldl' (\(a13 :: Int) (x12 :: Int) -> x12) (4294967294 :: Int) [])) v1_229;
    let { a9, b10 :: Integer; a9 = fromIntegral ((v1_229 * (3 :: Int)) .&. (xor (100 :: Int) v2_229)) * 2 ^ (65 :: Int) + 1; b10 = fromIntegral q5 };
    out 229 (show [a9 * b10, a9 - b10, a9 * a9, negate a9 `shiftR` 3, a9 .&. b10, xor a9 (negate b10), gcd a9 b10, abs b10, signum a9]);
    out 229 (show (fromInteger a9 :: Int, fromInteger b10 :: Word8, fromInteger a9 :: Double, compare a9 b10));
    out 229 (show (a9 `divMod` b10));
    out 229 (show (a9 `quotRem` (negate 7)));
    out 229 (show (fromIntegral b10 :: Int8, fromIntegral b10 :: Word, fromIntegral b10 * 3 :: Int32, popCount (fromIntegral b10 :: Int), testBit b10 5, (fromIntegral b10 :: Word16) `rotateL` 3));
    out 229 (show (minBound `div` (-1 :: Int)));
    return () }) (\e -> out 229 ("caught " ++ name e));
    catch (do { q6 <- f3_229 (0 :: Int) (xor (3 :: Int) v1_229);
    out 229 (showI q6);
    return () }) (\e -> out 229 ("caught " ++ name e));
    q7 <- mkA (replicate 4 (v2_229 `rem` (10 :: Int)));
    let { v14 :: A; v14 = q7 };
    catch (do { q8 <- f3_229 (0 :: Int) v1_229;
    q9 <- f3_229 (0 :: Int) q8;
    out 229 (showI q9);
    return () }) (\e -> out 229 ("caught " ++ name e));
    catch (do { q10 <- lenA v14;
    q11 <- f3_229 (7 :: Int) q10;
    out 229 (showI q11);
    return () }) (\e -> out 229 ("caught " ++ name e));
    catch (do { q12 <- readIORef v14;
    out 229 (showL (elems q12));
    return () }) (\e -> out 229 ("caught " ++ name e));
    catch (do { out 229 (showI v1_229);
    return () }) (\e -> out 229 ("caught " ++ name e));
    catch (do { out 229 (showI v2_229);
    return () }) (\e -> out 229 ("caught " ++ name e));
    return () }

main :: IO ()
main = do { program 1 p1; program 2 p2; program 3 p3; program 14 p14; program 76 p76; program 122 p122; program 124 p124; program 132 p132; program 188 p188; program 229 p229 }
