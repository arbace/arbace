{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 1: Int#, Word# and their carries, products and quotients, the corners primops.txt.pp defines.
-- Each corner twice: "rt" through NOINLINE functions of boxed arguments (the code generator's answer), "lit" on literals
-- (at -O1, GHC's constant folding's answer). Nothing undefined is asked (no division by zero, no minBound `quot` -1,
-- no shift outside 0..63).
module Main (main) where
import GHC.Exts

{-# NOINLINE mayOflo #-}
mayOflo :: Int -> Int -> Int
mayOflo (I# a) (I# b) = I# (mulIntMayOflo# a b)
{-# NOINLINE t2 #-}
t2 :: Int -> Int -> (Int, Int, Int)
t2 (I# a) (I# b) = case timesInt2# a b of (# c, h, l #) -> (I# c, I# h, I# l)
{-# NOINLINE addC #-}
addC :: Int -> Int -> (Int, Int)
addC (I# a) (I# b) = case addIntC# a b of (# r, c #) -> (I# r, I# c)
{-# NOINLINE subC #-}
subC :: Int -> Int -> (Int, Int)
subC (I# a) (I# b) = case subIntC# a b of (# r, c #) -> (I# r, I# c)
{-# NOINLINE qr #-}
qr :: Int -> Int -> (Int, Int)
qr (I# a) (I# b) = case quotRemInt# a b of (# q, r #) -> (I# q, I# r)
{-# NOINLINE neg #-}
neg :: Int -> Int
neg (I# a) = I# (negateInt# a)
{-# NOINLINE shl #-}
shl :: Int -> Int -> (Int, Int, Int)
shl (I# a) (I# s) = (I# (uncheckedIShiftL# a s), I# (uncheckedIShiftRA# a s), I# (uncheckedIShiftRL# a s))
{-# NOINLINE wAddC #-}
wAddC :: Word -> Word -> (Word, Int)
wAddC (W# a) (W# b) = case addWordC# a b of (# r, c #) -> (W# r, I# c)
{-# NOINLINE wSubC #-}
wSubC :: Word -> Word -> (Word, Int)
wSubC (W# a) (W# b) = case subWordC# a b of (# r, c #) -> (W# r, I# c)
{-# NOINLINE wPlus2 #-}
wPlus2 :: Word -> Word -> (Word, Word)
wPlus2 (W# a) (W# b) = case plusWord2# a b of (# h, l #) -> (W# h, W# l)
{-# NOINLINE wTimes2 #-}
wTimes2 :: Word -> Word -> (Word, Word)
wTimes2 (W# a) (W# b) = case timesWord2# a b of (# h, l #) -> (W# h, W# l)
{-# NOINLINE wQr2 #-}
wQr2 :: Word -> Word -> Word -> (Word, Word)
wQr2 (W# h) (W# l) (W# d) = case quotRemWord2# h l d of (# q, r #) -> (W# q, W# r)
{-# NOINLINE wqr #-}
wqr :: Word -> Word -> (Word, Word)
wqr (W# a) (W# b) = case quotRemWord# a b of (# q, r #) -> (W# q, W# r)
{-# NOINLINE wsh #-}
wsh :: Word -> Int -> (Word, Word)
wsh (W# a) (I# s) = (W# (uncheckedShiftL# a s), W# (uncheckedShiftRL# a s))

mx, mn :: Int
mx = maxBound
mn = minBound

p :: Show a => String -> a -> IO ()
p tag x = putStrLn (tag ++ " " ++ show x)

main :: IO ()
main = do
  -- mulIntMayOflo#: only "non-zero if there is any possibility" is promised; the raw value printed
  p "rt mayOflo 3 4" (mayOflo 3 4)
  p "rt mayOflo max 2" (mayOflo mx 2)
  p "rt mayOflo min -1" (mayOflo mn (-1))
  p "rt mayOflo min 1" (mayOflo mn 1)
  p "rt mayOflo 2^32 2^31" (mayOflo 4294967296 2147483648)
  p "rt mayOflo 2^32 2^32" (mayOflo 4294967296 4294967296)
  p "rt mayOflo -2^32 2^31" (mayOflo (-4294967296) 2147483648)
  p "rt mayOflo -3 5" (mayOflo (-3) 5)
  p "lit mayOflo max 2" (I# (mulIntMayOflo# 9223372036854775807# 2#))
  p "lit mayOflo 2^32 2^31" (I# (mulIntMayOflo# 4294967296# 2147483648#))
  p "lit mayOflo 3 4" (I# (mulIntMayOflo# 3# 4#))
  -- timesInt2#: (# needed, high, low #)
  p "rt timesInt2 3 4" (t2 3 4)
  p "rt timesInt2 -3 4" (t2 (-3) 4)
  p "rt timesInt2 max max" (t2 mx mx)
  p "rt timesInt2 min min" (t2 mn mn)
  p "rt timesInt2 min -1" (t2 mn (-1))
  p "rt timesInt2 2^32 -2^31" (t2 4294967296 (-2147483648))
  -- addIntC#, subIntC#: the second component non-zero on overflow
  p "rt addIntC max 1" (addC mx 1)
  p "rt addIntC min -1" (addC mn (-1))
  p "rt addIntC -1 -1" (addC (-1) (-1))
  p "rt subIntC min 1" (subC mn 1)
  p "rt subIntC max -1" (subC mx (-1))
  p "rt subIntC 0 min" (subC 0 mn)
  p "lit addIntC max 1" (case addIntC# 9223372036854775807# 1# of (# r, c #) -> (I# r, I# c))
  p "lit subIntC 0 min" (case subIntC# 0# (negateInt# 9223372036854775807# -# 1#) of (# r, c #) -> (I# r, I# c))
  -- quotRemInt#: truncation toward zero, the remainder's sign the dividend's
  p "rt quotRem -7 2" (qr (-7) 2)
  p "rt quotRem 7 -2" (qr 7 (-2))
  p "rt quotRem -7 -2" (qr (-7) (-2))
  p "rt quotRem min 2" (qr mn 2)
  p "rt quotRem min max" (qr mn mx)
  p "lit quotRem -7 2" (case quotRemInt# -7# 2# of (# q, r #) -> (I# q, I# r))
  p "rt negate min" (neg mn)
  -- shifts inside 0..63
  p "rt shifts -8 0" (shl (-8) 0)
  p "rt shifts -8 1" (shl (-8) 1)
  p "rt shifts -8 63" (shl (-8) 63)
  p "rt shifts max 63" (shl mx 63)
  p "rt shifts 1 63" (shl 1 63)
  p "lit shifts -8 63" (I# (uncheckedIShiftL# -8# 63#), I# (uncheckedIShiftRA# -8# 63#), I# (uncheckedIShiftRL# -8# 63#))
  -- Word#
  p "rt addWordC max 1" (wAddC maxBound 1)
  p "rt addWordC max max" (wAddC maxBound maxBound)
  p "rt subWordC 0 1" (wSubC 0 1)
  p "rt subWordC 1 1" (wSubC 1 1)
  p "rt plusWord2 max max" (wPlus2 maxBound maxBound)
  p "rt plusWord2 1 2" (wPlus2 1 2)
  p "rt timesWord2 max max" (wTimes2 maxBound maxBound)
  p "rt timesWord2 2^32 2^32" (wTimes2 4294967296 4294967296)
  p "rt quotRemWord2 1 0 2" (wQr2 1 0 2)
  p "rt quotRemWord2 0 max 7" (wQr2 0 maxBound 7)
  p "rt quotRemWord2 6 5 7" (wQr2 6 5 7)
  p "rt quotRemWord max 7" (wqr maxBound 7)
  p "rt wshift max 63" (wsh maxBound 63)
  p "lit timesWord2 max max" (case timesWord2# 18446744073709551615## 18446744073709551615## of (# h, l #) -> (W# h, W# l))
  p "lit subWordC 0 1" (case subWordC# 0## 1## of (# r, c #) -> (W# r, I# c))
  -- Int# <-> Word# and Double#
  p "conv int2Word -1" (let f (I# a) = W# (int2Word# a) in f (-1))
  p "conv word2Int max" (let f (W# a) = I# (word2Int# a) in f maxBound)
  p "conv word2Double max" (let f (W# a) = D# (word2Double# a) in f maxBound)
  p "conv word2Double 2^63+1" (let f (W# a) = D# (word2Double# a) in f 9223372036854775809)
  p "conv int2Double max" (let f (I# a) = D# (int2Double# a) in f mx)
  p "conv word2Float max" (let f (W# a) = F# (word2Float# a) in f maxBound)
  p "conv int2Float 2^24+1" (let f (I# a) = F# (int2Float# a) in f 16777217)
