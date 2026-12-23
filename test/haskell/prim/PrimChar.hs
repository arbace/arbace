{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 6: Char# beyond Unicode: chr# of 0x110000 and of larger and negative Int#s (primops.txt.pp says nothing of
-- chr#'s range), ord# back, the comparisons (unsigned or signed?), and the Word8/Word32 array writes of such a Char#. No show of
-- such a Char (base's showLitChar has its own rules): only ord#s and comparisons are printed. "rt": NOINLINE; "lit": literals.
module Main (main) where
import GHC.Exts
import GHC.IO (IO (..))

{-# NOINLINE rt #-}
rt :: Int -> (Int, Int, Int, Int)
rt (I# i) = let c = chr# i in (I# (ord# c), I# (gtChar# c '\x10FFFF'#), I# (ltChar# c 'a'#), I# (eqChar# c (chr# 0x110000#)))
{-# NOINLINE wide #-}
wide :: Int -> IO (Int, Int)
wide (I# i) = IO (\s -> case newByteArray# 8# s of
  (# s1, a #) -> case writeWideCharArray# a 0# (chr# i) s1 of
    s2 -> case writeCharArray# a 4# (chr# i) s2 of
      s3 -> case readWideCharArray# a 0# s3 of
        (# s4, w #) -> case readCharArray# a 4# s4 of
          (# s5, c #) -> (# s5, (I# (ord# w), I# (ord# c)) #))

p :: Show a => String -> a -> IO ()
p tag x = putStrLn (tag ++ " " ++ show x)

main :: IO ()
main = do
  mapM_ (\i -> p ("rt chr/ord/gt10FFFF/lt'a'/eq110000 " ++ show i) (rt i)) [0x10FFFF, 0x110000, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000000, -1, minBound]
  mapM_ (\i -> wide i >>= p ("rt wide/narrow char write " ++ show i)) [0x41, 0x1F600, 0x110000, 0x100000041, -1]
  p "lit ord (chr 0x110000)" (I# (ord# (chr# 0x110000#)))
  p "lit gtChar (chr -1) 'a'" (I# (gtChar# (chr# -1#) 'a'#))
  p "lit ord (chr -1)" (I# (ord# (chr# -1#)))
