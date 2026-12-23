{-# LANGUAGE ScopedTypeVariables, BangPatterns, RankNTypes, ExistentialQuantification #-}
-- made by test/core/diff/managed/gen.py: seeds 14 to 498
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

p267 :: IO ()
p267 = do { let { v1 :: [Int]; v1 = [(5 :: Int), (-1 :: Int), (255 :: Int)] };
    v2 <- evaluate (v1 :: [Int]);
    let { f3 :: Int -> IO Bool;
f3 p4 = return $! ((foldl' (\(a6 :: Int) (x5 :: Int) -> (case (VN (VA (-2147483649 :: Int)) (VA (-4611686018427387905 :: Int))) of { VA m8 -> p4; VB m9 m10 -> x5; VN m11 m12 -> a6 })) (p4 `div` (10 :: Int)) [p4 | x7 <- v2]) == (ftoi (if (p4 /= p4) then (5e-324 :: Double) else (4611686018427387904.0 :: Double)))) };
    catch (do { q2 <- f3 (ftoi (0.5 :: Double));
    out 267 (showB q2);
    return () }) (\e -> out 267 ("caught " ++ name e));
    catch (do { r <- try ((do { let { v15 :: V; v15 = (VB (5 :: Int) "Zz9") };;
    return () })) :: IO (Either ArithException ());
    out 267 (show r);
    a13 <- bracket (do { out 267 "acquire"; return 5 }) (\n -> out 267 ("release " ++ show n)) (\a13 -> ((\(x16 :: Int) -> do { q3 <- mkA (replicate 4 (1 :: Int));;
    q4 <- rd q3 (0 :: Int);;
    return q4 }) (if (a13 == a13) then (2 :: Int) else a13))) `catch` (\(E1 b14) -> (do { q5 <- mkA (replicate 1 b14);;
    q6 <- rd q5 (0 :: Int);;
    return $! q6 }));
    out 267 (showI a13);
    (evaluate (length [(case (VA (max (7 :: Int) (3 :: Int))) of { VA m17 -> ((4611686018427387903 :: Int) - (10 :: Int)); VB m18 m19 -> (m18 - m18); VN m20 m21 -> (7 :: Int) }), a13 `div` 0]) >>= \n -> out 267 (show n)) `onException` out 267 "not here";
    ((throwIO (E1 1) `finally` throwIO (E2 "f")) `catch` \(E2 s) -> out 267 s) `catch` \(E1 n) -> out 267 (show n);
    _ <- evaluate (if a13 > 0 then a13 else error "neg");
    mask (\restore -> restore ((do { v22 <- evaluate ((2 :: Int) :: Int);;
    return () })) `onException` out 267 "masked");
    return () }) (\e -> out 267 ("caught " ++ name e));
    catch (do { out 267 (showI ((case (VB (-3 :: Int) "") of { VA m23 -> m23; VB m24 m25 -> (3 :: Int); VN m26 m27 -> (1 :: Int) }) + (0 :: Int)));
    return () }) (\e -> out 267 ("caught " ++ name e));
    catch (do { out 267 (showL v1);
    return () }) (\e -> out 267 ("caught " ++ name e));
    catch (do { out 267 (showL v2);
    return () }) (\e -> out 267 ("caught " ++ name e));
    return () }

p291 :: IO ()
p291 = do { let { v1 :: Int; v1 = (-3 :: Int) };
    let { f2 :: [Int] -> Int -> IO [Int];
f2 l3 p4 = do { tick;
    case l3 of { [] -> return $! [v1]; (h5 : t6) -> do { q3 <- foldM (\(a8 :: Int) (x7 :: Int) -> do { q2 <- (\(x9 :: Int) -> return $! x7) (7 :: Int);
    return q2 }) (negate p4) (reverse [(-2 :: Int)]);
    q4 <- f2 t6 h5;
    return $! (cutL (q3 : q4)) } } } };
    catch (do { q5 <- f2 [(5 :: Int), (-1 :: Int), (9007199254740992 :: Int), (9007199254740990 :: Int)] v1;
    q6 <- f2 q5 (if (v1 == (5 :: Int)) then (5 :: Int) else v1);
    out 291 (showL q6);
    return () }) (\e -> out 291 ("caught " ++ name e));
    catch (do { q7 <- f2 [] v1;
    let { a10, b11 :: [Int]; a10 = (reverse [(1 :: Int), v1, v1]); b11 = (filter (\(x12 :: Int) -> (x12 <= v1)) q7) };
    out 291 (show (sort a10, nub (a10 ++ b11), zip a10 (cycle [1 :: Int, 2]), span (< 5) a10, partition even b11, group b11));
    out 291 (show (foldr (\x r -> if x > 100 then [x] else x : r) [] (a10 ++ [101, undefined])));
    out 291 (show (sortBy (\x y -> compare y x) a10, isPrefixOf a10 b11, lookup 3 (zip a10 b11), a10 \\ b11));
    out 291 (show (Map.toList (Map.fromListWith (+) [(x `mod` 3, x) | x <- a10 ++ b11])));
    out 291 (show (words "a  b c", unwords ["x", "y"], lines "p\nq\n", map toUpper "abz", ord 'a'));
    out 291 (show (maximum a10));
    out 291 (show (scanl (-) 1 b11, intercalate [0] [a10, b11], transpose [a10, b11]));
    out 291 (show (read (show a10) == a10));
    return () }) (\e -> out 291 ("caught " ++ name e));
    catch (do { a13 <- newIORef (0 :: Int);
    let { f :: Int -> Int; f x | x > 100 = y | y == 3, even x = y + y | otherwise = y * x + z where { y = unsafePerformIO (do { modifyIORef a13 (+ 1); return (x + (negate ((1 :: Int) .|. (-7 :: Int)))) }); z = y - x } };
    out 291 (show (f (xor (min v1 v1) (case (VB v1 "q\"uo\\te") of { VA m15 -> v1; VB m16 m17 -> v1; VN m18 m19 -> (10 :: Int) }))));
    let { b14 = f 2 };
    out 291 (show [b14, b14, b14]);
    n <- readIORef a13;
    out 291 (show n);
    let { e = throw (E1 5) :: Int };
    r <- try (evaluate e);
    q <- try (evaluate (e + 1));
    out 291 (either (\(E1 n) -> show n) show r ++ either (\(E1 n) -> show n) show q);
    return () }) (\e -> out 291 ("caught " ++ name e));
    catch (do { out 291 (showI v1);
    return () }) (\e -> out 291 ("caught " ++ name e));
    return () }

v1_498 :: Int
v1_498 = (-2 :: Int)
f2_498 :: Int -> Double -> IO Double
f2_498 !n4 !p5 = if (n4 <= (0 :: Int)) then return $! p5 else g3_498 (n4 - (1 :: Int)) (abs ((-0.0 :: Double) + (0.5 :: Double)))
g3_498 :: Int -> Double -> IO Double
g3_498 !n6 !p7 = if (n6 <= (0 :: Int)) then return p7 else if (p7 /= (sqrt p7)) then f2_498 (n6 - (1 :: Int)) ((p7 + (9007199254740993.0 :: Double)) / (sqrt p7)) else f2_498 (n6 - (1 :: Int)) (sqrt p7)
f8_498 :: Int -> Int -> IO Int
f8_498 n9 p10 = do { tick;
    if (n9 <= (0 :: Int)) then return (length "q\"uo\\te") else do { q4 <- f8_498 (n9 - (2 :: Int)) (-1 :: Int);
    v11 <- newIORef (q4 :: Int);
    catchAny (do { let { loopi12 :: Int -> IO (); loopi12 i12 = if i12 < 4 then do { tick;
    writeIORef v11 (n9 `unsafeShiftR` 5);
    out 498 (showI (length []));
    q7 <- readIORef v11;
    if (q7 <= n9) then do { q8 <- mkA (replicate 5 n9);
    q9 <- rd q8 (0 :: Int);
    throw (E1 q9) } else do { q10 <- readIORef v11;
    writeIORef v11 $! (v1_498 `quot` q10);
    loopi12 (i12 + 1) } } else return () } in loopi12 0;
    let { v13 :: String; v13 = (cutS ("Zz9" ++ "a")) };
    return () }) (do { q11 <- readIORef v11;
    out 498 (showI ((max q11 v1_498) + (ftoi (3.0 :: Double))));
    return () });
    q12 <- readIORef v11;
    let { v17 :: Bool; v17 = (q12 <= (foldl (\(a16 :: Int) (x15 :: Int) -> x15) (-4294967295 :: Int) [(-7 :: Int), (-7 :: Int), (5 :: Int)])) };
    q13 <- mkA (replicate 4 (-1 :: Int));
    q14 <- rd q13 (0 :: Int);
    out 498 (showI q14);
    let { loopi18 :: Int -> IO (); loopi18 i18 = if i18 < 1 then do { tick;
    escape 16 (do { let { loopi19 :: Int -> IO (); loopi19 i19 = if i19 < 3 then do { tick;
    let { v21 :: (Int -> IO Int); v21 = (\(x20 :: Int) -> return $! i19) };
    let { v22 :: String; v22 = "Zz9" };
    let { v23 :: Int; v23 = n9 };
    loopi19 (i19 + 1) } else return () } in loopi19 0;
    if (i18 < i18) then throwIO (Esc 16) else return ();
    return () }) (return ());
    loopi18 (i18 + 1) } else return () } in loopi18 0;
    f8_498 (n9 - (1 :: Int)) (v1_498 + v1_498) } }
p498 :: IO ()
p498 = do { catch (do { let { a24, b25 :: Double; a24 = ((itof (5 :: Int)) - (abs (5e-324 :: Double))); b25 = (negate ((-1.5 :: Double) * (4611686018427387904.0 :: Double))) };
    out 498 (show (isNaN a24, a24 == a24, a24 < b25, compare a24 b25, isNegativeZero b25, isInfinite a24));
    out 498 (show (max a24 b25 == a24, signum b25 == b25, floatDigits a24, properFraction 2.75 :: (Int, Double)));
    out 498 (show (round (2.5 :: Double) :: Int, round (-3.5 :: Double) :: Int, ceiling (0.1 :: Double) :: Int, floor (-0.5 :: Double) :: Int, truncate (1e10 :: Double) :: Int));
    out 498 (show (if isNaN a24 || isInfinite a24 then (0, 0) else decodeFloat a24));
    out 498 (show (if isNaN b25 then 0 else b25));
    out 498 (show (realToFrac b25 * (0 :: Float) == 0, fromIntegral (3 :: Int) / 2 :: Float));
    return () }) (\e -> out 498 ("caught " ++ name e));
    catch (do { q19 <- f8_498 (2 :: Int) v1_498;
    let { a26 :: Int; a26 = q19 };
    out 498 (show [area (Sq a26), twice (Sq a26), area Un, twice Un, area [Sq 1, Sq a26], twice [[Un], []], area (Sq 2, [Un, Un])]);
    out 498 (show (sum [ twice s | Any s <- [Any (Sq a26), Any Un, Any [(Un, Sq 3)]] ]));
    out 498 (show (Rec { rx = negate a26, ry = Just (-1.5) }, a26 :+: 3 :+: Nil (-2), [minBound .. maxBound :: Un]));
    out 498 (show (compare (Rec a26 Nothing) (Rec a26 (Just 0)), (1 :+: Nil a26) < (1 :+: Nil 4), Left a26 == (Right True :: Either Int Bool)));
    let { depth :: forall b. Show b => Int -> b -> String; depth n x = if n <= 0 then show x else depth (n - 1) (x, n) };
    out 498 (depth 3 a26);
    return () }) (\e -> out 498 ("caught " ++ name e));
    catch (do { let { a27 :: Int; a27 = ((v1_498 - v1_498) .|. (length "tab\tnl\n")); b28 :: [Int]; b28 = [a27, undefined, throw (E1 a27), v1_498 `div` 0] };
    out 498 (show (length b28));
    out 498 (show (take 1 b28));
    out 498 (show (take 6 (iterate (\a27 -> ((a27 .&. a27) - (a27 + a27))) a27)));
    out 498 (show (fst (a27, error "never" :: Int)));
    out 498 (let { fibs = 0 : 1 : zipWith (+) fibs (drop 1 fibs) } in show (fibs !! 90 :: Int));
    out 498 (show (or (map (> a27) (a27 + 1 : b28))));
    out 498 (show (b28 !! 3));
    return () }) (\e -> out 498 ("caught " ++ name e));
    v29 <- evaluate ((VB v1_498 (show v1_498)) :: V);
    catch (do { out 498 (showV v29);
    return () }) (\e -> out 498 ("caught " ++ name e));
    catch (do { out 498 (showI v1_498);
    return () }) (\e -> out 498 ("caught " ++ name e));
    return () }

main :: IO ()
main = do { program 14 p14; program 76 p76; program 124 p124; program 188 p188; program 267 p267; program 291 p291; program 498 p498 }
