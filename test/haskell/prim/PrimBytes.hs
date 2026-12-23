{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 5: byte arrays: copyMutableByteArray# within one array (overlap allowed, both directions), compareByteArrays#
-- (only the sign promised: the raw value printed, then its sign), unaligned indexWord8ArrayAs* and the element reads of every
-- width and sign, the atomics' returned value (casIntArray#, fetch*IntArray#, the sized cas), shrinkMutableByteArray# and
-- resizeMutableByteArray# (the content kept, the size reported). Little endian assumed (amd64, arm64).
module Main (main) where
import GHC.Exts
import GHC.IO (IO (..))
import GHC.Word
import GHC.Int

data MBA = MBA (MutableByteArray# RealWorld)
data BA = BA ByteArray#

newBA :: Int -> IO MBA
newBA (I# n) = IO (\s -> case newByteArray# n s of (# s', a #) -> (# s', MBA a #))
fill :: MBA -> [Word8] -> IO ()
fill (MBA a) ws = mapM_ (\(I# i, W8# w) -> IO (\s -> (# writeWord8Array# a i w s, () #))) (zip [0 ..] ws)
dump :: MBA -> Int -> IO [Word8]
dump (MBA a) n = mapM (\(I# i) -> IO (\s -> case readWord8Array# a i s of (# s', w #) -> (# s', W8# w #))) [0 .. n - 1]
freeze :: MBA -> IO BA
freeze (MBA a) = IO (\s -> case unsafeFreezeByteArray# a s of (# s', b #) -> (# s', BA b #))
copyM :: MBA -> Int -> Int -> Int -> IO ()
copyM (MBA a) (I# so) (I# d) (I# n) = IO (\s -> (# copyMutableByteArray# a so a d n s, () #))
{-# NOINLINE cmpBA #-}
cmpBA :: BA -> Int -> BA -> Int -> Int -> Int
cmpBA (BA a) (I# ao) (BA b) (I# bo) (I# n) = I# (compareByteArrays# a ao b bo n)
sizeM :: MBA -> IO Int
sizeM (MBA a) = IO (\s -> case getSizeofMutableByteArray# a s of (# s', n #) -> (# s', I# n #))

p :: Show a => String -> a -> IO ()
p tag x = putStrLn (tag ++ " " ++ show x)

main :: IO ()
main = do
  -- overlapping copies within one array
  a <- newBA 16; fill a [0 .. 15]; copyM a 0 3 8; dump a 16 >>= p "copyMutableByteArray 0->3 n8"
  b <- newBA 16; fill b [0 .. 15]; copyM b 3 0 8; dump b 16 >>= p "copyMutableByteArray 3->0 n8"
  c <- newBA 16; fill c [0 .. 15]; copyM c 2 2 8; dump c 16 >>= p "copyMutableByteArray 2->2 n8"
  d <- newBA 16; fill d [0 .. 15]; copyM d 4 1 0; dump d 16 >>= p "copyMutableByteArray n0"
  -- compareByteArrays#
  x <- newBA 8; fill x [1, 2, 3, 200, 5, 6, 7, 8]; xa <- freeze x
  y <- newBA 8; fill y [1, 2, 3, 4, 5, 6, 7, 9]; ya <- freeze y
  let cmp t a1 o1 b1 o2 n = let r = cmpBA a1 o1 b1 o2 n in p ("compareByteArrays " ++ t) (r, signum r)
  cmp "x y 0 0 8" xa 0 ya 0 8
  cmp "y x 0 0 8" ya 0 xa 0 8
  cmp "x y 0 0 3" xa 0 ya 0 3
  cmp "x y 4 4 3" xa 4 ya 4 3
  cmp "x y 4 4 4" xa 4 ya 4 4
  cmp "x x 0 0 0" xa 0 xa 0 0
  cmp "x x 1 0 1" xa 1 xa 0 1
  -- unaligned and sized reads of one array
  u <- newBA 16; fill u [0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90]; BA ua <- freeze u
  p "indexWord8ArrayAsWord16 1" (W16# (indexWord8ArrayAsWord16# ua 1#))
  p "indexWord8ArrayAsInt16 1" (I16# (indexWord8ArrayAsInt16# ua 1#))
  p "indexWord8ArrayAsWord32 3" (W32# (indexWord8ArrayAsWord32# ua 3#))
  p "indexWord8ArrayAsInt32 3" (I32# (indexWord8ArrayAsInt32# ua 3#))
  p "indexWord8ArrayAsWord64 5" (W64# (indexWord8ArrayAsWord64# ua 5#))
  p "indexWord8ArrayAsInt64 5" (I64# (indexWord8ArrayAsInt64# ua 5#))
  p "indexWord8ArrayAsInt 7" (I# (indexWord8ArrayAsInt# ua 7#))
  p "indexWord8ArrayAsChar 1" (C# (indexWord8ArrayAsChar# ua 1#))
  p "indexWord8ArrayAsDouble 1" (D# (indexWord8ArrayAsDouble# ua 1#))
  p "indexInt8Array 3" (I8# (indexInt8Array# ua 3#))
  p "indexInt16Array 3" (I16# (indexInt16Array# ua 3#))
  p "indexInt32Array 1" (I32# (indexInt32Array# ua 1#))
  p "indexWord16Array 7" (W16# (indexWord16Array# ua 7#))
  p "indexCharArray 2" (C# (indexCharArray# ua 2#))
  p "indexIntArray 1" (I# (indexIntArray# ua 1#))
  -- atomics: the value returned
  MBA t <- newBA 16; fill (MBA t) (replicate 16 0)
  let io f = IO (\s -> case f s of (# s', r #) -> (# s', I# r #))
  _ <- IO (\s -> (# writeIntArray# t 0# 10# s, () #))
  io (casIntArray# t 0# 10# 20#) >>= p "casIntArray hit 10->20"
  io (casIntArray# t 0# 10# 30#) >>= p "casIntArray miss 10->30"
  io (fetchAddIntArray# t 0# 5#) >>= p "fetchAddIntArray 5"
  io (fetchSubIntArray# t 0# 3#) >>= p "fetchSubIntArray 3"
  io (fetchAndIntArray# t 0# 6#) >>= p "fetchAndIntArray 6"
  io (fetchOrIntArray# t 0# 9#) >>= p "fetchOrIntArray 9"
  io (fetchXorIntArray# t 0# 15#) >>= p "fetchXorIntArray 15"
  io (fetchNandIntArray# t 0# 3#) >>= p "fetchNandIntArray 3"
  io (atomicReadIntArray# t 0#) >>= p "atomicReadIntArray"
  _ <- IO (\s -> (# atomicWriteIntArray# t 1# -1# s, () #))
  r8 <- IO (\s -> case casInt8Array# t 8# (intToInt8# -1#) (intToInt8# 5#) s of (# s', r #) -> (# s', I8# r #))
  p "casInt8Array hit -1->5 (byte 8)" r8
  r8' <- IO (\s -> case casInt8Array# t 9# (intToInt8# 0#) (intToInt8# 5#) s of (# s', r #) -> (# s', I8# r #))
  p "casInt8Array miss 0->5 (byte 9)" r8'
  r16 <- IO (\s -> case casInt16Array# t 5# (intToInt16# -1#) (intToInt16# 7#) s of (# s', r #) -> (# s', I16# r #))
  p "casInt16Array hit -1->7 (half 5)" r16
  r32 <- IO (\s -> case casInt32Array# t 3# (intToInt32# -1#) (intToInt32# 9#) s of (# s', r #) -> (# s', I32# r #))
  p "casInt32Array hit -1->9 (word 3)" r32
  dump (MBA t) 16 >>= p "after the atomics"
  -- shrink and resize
  g <- newBA 16; fill g [0 .. 15]
  let MBA ga = g
  _ <- IO (\s -> (# shrinkMutableByteArray# ga 5# s, () #))
  sizeM g >>= p "shrinkMutableByteArray 16->5 size"
  dump g 5 >>= p "shrinkMutableByteArray content"
  h <- IO (\s -> case resizeMutableByteArray# ga 12# s of (# s', r #) -> (# s', MBA r #))
  sizeM h >>= p "resizeMutableByteArray 5->12 size"
  dump h 5 >>= p "resizeMutableByteArray 5->12 kept"
  let MBA ha = h
  k <- IO (\s -> case resizeMutableByteArray# ha 3# s of (# s', r #) -> (# s', MBA r #))
  sizeM k >>= p "resizeMutableByteArray 12->3 size"
  dump k 3 >>= p "resizeMutableByteArray 12->3 kept"
