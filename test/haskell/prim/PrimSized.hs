{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 2: the sized integers Int8# .. Word64#: narrowing from Int#/Word# (intToInt8# of an out-of-range Int#),
-- each operation's wrap, quot/rem's signs, shifts inside the width, the signed/unsigned conversions. Each line: the operation's
-- inputs then [value, +, -, *, quot, rem, negate, shiftL, shiftRA, shiftRL, as word, <, >] for IntN, and
-- [value, +, -, *, quot, rem, shiftL, shiftRL, and, not, as int, <] for WordN. "rt": through NOINLINE functions; "lit": literals.
module Main (main) where
import GHC.Exts
import GHC.Int
import GHC.Word
{-# NOINLINE i8 #-}
i8 :: Int -> Int -> Int -> [Int]
i8 (I# a0) (I# b0) (I# s) = let a = intToInt8# a0; b = intToInt8# b0 in
  [ I# (int8ToInt# a), I# (int8ToInt# (plusInt8# a b)), I# (int8ToInt# (subInt8# a b)), I# (int8ToInt# (timesInt8# a b))
  , I# (int8ToInt# (quotInt8# a b)), I# (int8ToInt# (remInt8# a b)), I# (int8ToInt# (negateInt8# a))
  , I# (int8ToInt# (uncheckedShiftLInt8# a s)), I# (int8ToInt# (uncheckedShiftRAInt8# a s)), I# (int8ToInt# (uncheckedShiftRLInt8# a s))
  , I# (word2Int# (word8ToWord# (int8ToWord8# a))), I# (ltInt8# a b), I# (gtInt8# a b) ]
{-# NOINLINE w8 #-}
w8 :: Word -> Word -> Int -> [Word]
w8 (W# a0) (W# b0) (I# s) = let a = wordToWord8# a0; b = wordToWord8# b0 in
  [ W# (word8ToWord# a), W# (word8ToWord# (plusWord8# a b)), W# (word8ToWord# (subWord8# a b)), W# (word8ToWord# (timesWord8# a b))
  , W# (word8ToWord# (quotWord8# a b)), W# (word8ToWord# (remWord8# a b))
  , W# (word8ToWord# (uncheckedShiftLWord8# a s)), W# (word8ToWord# (uncheckedShiftRLWord8# a s))
  , W# (word8ToWord# (andWord8# a b)), W# (word8ToWord# (notWord8# a))
  , W# (int2Word# (int8ToInt# (word8ToInt8# a))), W# (int2Word# (ltWord8# a b)) ]
{-# NOINLINE i16 #-}
i16 :: Int -> Int -> Int -> [Int]
i16 (I# a0) (I# b0) (I# s) = let a = intToInt16# a0; b = intToInt16# b0 in
  [ I# (int16ToInt# a), I# (int16ToInt# (plusInt16# a b)), I# (int16ToInt# (subInt16# a b)), I# (int16ToInt# (timesInt16# a b))
  , I# (int16ToInt# (quotInt16# a b)), I# (int16ToInt# (remInt16# a b)), I# (int16ToInt# (negateInt16# a))
  , I# (int16ToInt# (uncheckedShiftLInt16# a s)), I# (int16ToInt# (uncheckedShiftRAInt16# a s)), I# (int16ToInt# (uncheckedShiftRLInt16# a s))
  , I# (word2Int# (word16ToWord# (int16ToWord16# a))), I# (ltInt16# a b), I# (gtInt16# a b) ]
{-# NOINLINE w16 #-}
w16 :: Word -> Word -> Int -> [Word]
w16 (W# a0) (W# b0) (I# s) = let a = wordToWord16# a0; b = wordToWord16# b0 in
  [ W# (word16ToWord# a), W# (word16ToWord# (plusWord16# a b)), W# (word16ToWord# (subWord16# a b)), W# (word16ToWord# (timesWord16# a b))
  , W# (word16ToWord# (quotWord16# a b)), W# (word16ToWord# (remWord16# a b))
  , W# (word16ToWord# (uncheckedShiftLWord16# a s)), W# (word16ToWord# (uncheckedShiftRLWord16# a s))
  , W# (word16ToWord# (andWord16# a b)), W# (word16ToWord# (notWord16# a))
  , W# (int2Word# (int16ToInt# (word16ToInt16# a))), W# (int2Word# (ltWord16# a b)) ]
{-# NOINLINE i32 #-}
i32 :: Int -> Int -> Int -> [Int]
i32 (I# a0) (I# b0) (I# s) = let a = intToInt32# a0; b = intToInt32# b0 in
  [ I# (int32ToInt# a), I# (int32ToInt# (plusInt32# a b)), I# (int32ToInt# (subInt32# a b)), I# (int32ToInt# (timesInt32# a b))
  , I# (int32ToInt# (quotInt32# a b)), I# (int32ToInt# (remInt32# a b)), I# (int32ToInt# (negateInt32# a))
  , I# (int32ToInt# (uncheckedShiftLInt32# a s)), I# (int32ToInt# (uncheckedShiftRAInt32# a s)), I# (int32ToInt# (uncheckedShiftRLInt32# a s))
  , I# (word2Int# (word32ToWord# (int32ToWord32# a))), I# (ltInt32# a b), I# (gtInt32# a b) ]
{-# NOINLINE w32 #-}
w32 :: Word -> Word -> Int -> [Word]
w32 (W# a0) (W# b0) (I# s) = let a = wordToWord32# a0; b = wordToWord32# b0 in
  [ W# (word32ToWord# a), W# (word32ToWord# (plusWord32# a b)), W# (word32ToWord# (subWord32# a b)), W# (word32ToWord# (timesWord32# a b))
  , W# (word32ToWord# (quotWord32# a b)), W# (word32ToWord# (remWord32# a b))
  , W# (word32ToWord# (uncheckedShiftLWord32# a s)), W# (word32ToWord# (uncheckedShiftRLWord32# a s))
  , W# (word32ToWord# (andWord32# a b)), W# (word32ToWord# (notWord32# a))
  , W# (int2Word# (int32ToInt# (word32ToInt32# a))), W# (int2Word# (ltWord32# a b)) ]
{-# NOINLINE i64 #-}
i64 :: Int -> Int -> Int -> [Int]
i64 (I# a0) (I# b0) (I# s) = let a = intToInt64# a0; b = intToInt64# b0 in
  [ I# (int64ToInt# a), I# (int64ToInt# (plusInt64# a b)), I# (int64ToInt# (subInt64# a b)), I# (int64ToInt# (timesInt64# a b))
  , I# (int64ToInt# (quotInt64# a b)), I# (int64ToInt# (remInt64# a b)), I# (int64ToInt# (negateInt64# a))
  , I# (int64ToInt# (uncheckedIShiftL64# a s)), I# (int64ToInt# (uncheckedIShiftRA64# a s)), I# (int64ToInt# (uncheckedIShiftRL64# a s))
  , I# (word2Int# (word64ToWord# (int64ToWord64# a))), I# (ltInt64# a b), I# (gtInt64# a b) ]
{-# NOINLINE w64 #-}
w64 :: Word -> Word -> Int -> [Word]
w64 (W# a0) (W# b0) (I# s) = let a = wordToWord64# a0; b = wordToWord64# b0 in
  [ W# (word64ToWord# a), W# (word64ToWord# (plusWord64# a b)), W# (word64ToWord# (subWord64# a b)), W# (word64ToWord# (timesWord64# a b))
  , W# (word64ToWord# (quotWord64# a b)), W# (word64ToWord# (remWord64# a b))
  , W# (word64ToWord# (uncheckedShiftL64# a s)), W# (word64ToWord# (uncheckedShiftRL64# a s))
  , W# (word64ToWord# (and64# a b)), W# (word64ToWord# (not64# a))
  , W# (int2Word# (int64ToInt# (word64ToInt64# a))), W# (int2Word# (ltWord64# a b)) ]

p :: Show a => String -> a -> IO ()
p tag x = putStrLn (tag ++ " " ++ show x)

main :: IO ()
main = do
  let ins = [(127, 1, 1), (-128, -3, 7), (200, 3, 3), (-200, 7, 1), (40000, -3, 15), (-40000, 9, 31), (3000000000, 5, 31), (-1, 2, 63), (minBound, 3, 0)]
      wns = [(255, 1, 1), (256, 3, 7), (300, 7, 3), (65535, 2, 15), (70000, 3, 31), (4294967295, 2, 31), (maxBound, 3, 63), (0, 1, 0)]
  mapM_ (\(a, b, s) -> p ("rt i8 " ++ show (a, b, s)) (i8 a b (min s 7))) ins
  mapM_ (\(a, b, s) -> p ("rt i16 " ++ show (a, b, s)) (i16 a b (min s 15))) ins
  mapM_ (\(a, b, s) -> p ("rt i32 " ++ show (a, b, s)) (i32 a b (min s 31))) ins
  mapM_ (\(a, b, s) -> p ("rt i64 " ++ show (a, b, s)) (i64 a b s)) ins
  mapM_ (\(a, b, s) -> p ("rt w8 " ++ show (a, b, s)) (w8 a b (min s 7))) wns
  mapM_ (\(a, b, s) -> p ("rt w16 " ++ show (a, b, s)) (w16 a b (min s 15))) wns
  mapM_ (\(a, b, s) -> p ("rt w32 " ++ show (a, b, s)) (w32 a b (min s 31))) wns
  mapM_ (\(a, b, s) -> p ("rt w64 " ++ show (a, b, s)) (w64 a b s)) wns
  p "lit Int8 200" (fromIntegral (200 :: Int) :: Int8)
  p "lit Int8 quot -128 3" (I# (int8ToInt# (quotInt8# (intToInt8# -128#) (intToInt8# 3#))))
  p "lit Word8 300" (W# (word8ToWord# (wordToWord8# 300##)))
  p "lit Int16 -40000" (I# (int16ToInt# (intToInt16# -40000#)))
  p "lit Int32 3000000000" (I# (int32ToInt# (intToInt32# 3000000000#)))
  p "lit Int8 shiftRL -1 1" (I# (int8ToInt# (uncheckedShiftRLInt8# (intToInt8# -1#) 1#)))
  p "lit Int32 shiftRL -1 1" (I# (int32ToInt# (uncheckedShiftRLInt32# (intToInt32# -1#) 1#)))
  p "lit Word16 not 0" (W# (word16ToWord# (notWord16# (wordToWord16# 0##))))
