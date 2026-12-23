{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 4: Double# and Float#: truncation to Int# inside Int#'s range (outside it primops.txt.pp says the result
-- is undefined: not asked), decodeDouble_2Int#, decodeDouble_Int64#, decodeFloat_Int# (zeros, denormals, the largest, infinities
-- and NaNs), float2Double# and double2Float# (rounding, NaN payloads, overflow, underflow), the four FMAs of each with signed
-- zeros and a product that only a fused operation keeps, negation and fabs of zeros and NaNs. min/max with NaNs or equal
-- zeros are unspecified (primops.txt.pp): not asked. Floats are printed as their bits. "rt": NOINLINE functions; "lit": literals.
module Main (main) where
import GHC.Exts
import GHC.Word
import Numeric (showHex)

hx :: Word -> String
hx w = "0x" ++ showHex w ""
dbits :: Double -> String
dbits (D# d) = hx (W# (word64ToWord# (castDoubleToWord64# d)))
fbits :: Float -> String
fbits (F# f) = hx (W# (word32ToWord# (castFloatToWord32# f)))
dOf :: Word -> Double
dOf (W# w) = D# (castWord64ToDouble# (wordToWord64# w))
fOf :: Word -> Float
fOf (W# w) = F# (castWord32ToFloat# (wordToWord32# w))

{-# NOINLINE d2i #-}
d2i :: Double -> Int
d2i (D# d) = I# (double2Int# d)
{-# NOINLINE f2i #-}
f2i :: Float -> Int
f2i (F# f) = I# (float2Int# f)
{-# NOINLINE dec2 #-}
dec2 :: Double -> (Int, Word, Word, Int)
dec2 (D# d) = case decodeDouble_2Int# d of (# s, h, l, e #) -> (I# s, W# h, W# l, I# e)
{-# NOINLINE dec64 #-}
dec64 :: Double -> (Int, Int)
dec64 (D# d) = case decodeDouble_Int64# d of (# m, e #) -> (I# (int64ToInt# m), I# e)
{-# NOINLINE decF #-}
decF :: Float -> (Int, Int)
decF (F# f) = case decodeFloat_Int# f of (# m, e #) -> (I# m, I# e)
{-# NOINLINE f2d #-}
f2d :: Float -> Double
f2d (F# f) = D# (float2Double# f)
{-# NOINLINE d2f #-}
d2f :: Double -> Float
d2f (D# d) = F# (double2Float# d)
{-# NOINLINE fmasD #-}
fmasD :: Double -> Double -> Double -> [Double]
fmasD (D# x) (D# y) (D# z) = [D# (fmaddDouble# x y z), D# (fmsubDouble# x y z), D# (fnmaddDouble# x y z), D# (fnmsubDouble# x y z)]
{-# NOINLINE fmasF #-}
fmasF :: Float -> Float -> Float -> [Float]
fmasF (F# x) (F# y) (F# z) = [F# (fmaddFloat# x y z), F# (fmsubFloat# x y z), F# (fnmaddFloat# x y z), F# (fnmsubFloat# x y z)]
{-# NOINLINE negs #-}
negs :: Double -> [Double]
negs (D# d) = [D# (negateDouble# d), D# (fabsDouble# d), D# (sqrtDouble# d)]
{-# NOINLINE negsF #-}
negsF :: Float -> [Float]
negsF (F# d) = [F# (negateFloat# d), F# (fabsFloat# d), F# (sqrtFloat# d)]

p :: String -> String -> IO ()
p tag x = putStrLn (tag ++ " " ++ x)

main :: IO ()
main = do
  let ds = [0.5, -0.5, 2.9, -2.9, 4503599627370497, -9.2233720368547748e18, 9.2233720368547748e18 / 2, 1e-300]
  mapM_ (\d -> p ("rt double2Int " ++ dbits d) (show (d2i d))) ds
  mapM_ (\f -> p ("rt float2Int " ++ fbits f) (show (f2i f))) [0.5, -0.5, 2.9, -2.9, 16777217, -9.223372e18, 1e-30 :: Float]
  let specials = map dOf [0, 0x8000000000000000, 0x3ff0000000000000, 0xbff8000000000000, 1, 0x000fffffffffffff, 0x0010000000000000,
                          0x7fefffffffffffff, 0x7ff0000000000000, 0xfff0000000000000, 0x7ff8000000000000, 0xfff8000000000001, 0x7ff0000000000001]
  mapM_ (\d -> p ("rt decodeDouble_2Int " ++ dbits d) (show (dec2 d))) specials
  mapM_ (\d -> p ("rt decodeDouble_Int64 " ++ dbits d) (show (dec64 d))) specials
  let fspecials = map fOf [0, 0x80000000, 0x3f800000, 0xbfc00000, 1, 0x007fffff, 0x00800000, 0x7f7fffff, 0x7f800000, 0xff800000, 0x7fc00000, 0xffc00001, 0x7f800001]
  mapM_ (\f -> p ("rt decodeFloat_Int " ++ fbits f) (show (decF f))) fspecials
  mapM_ (\f -> p ("rt float2Double " ++ fbits f) (dbits (f2d f))) fspecials
  let dsp = map dOf [0x3ff0000010000000, 0x3ff0000010000001, 0x3ff0000030000000, 0x47efffffe0000000, 0x47efffffefffffff, 0x47f0000000000000,
                     0x36a0000000000000, 0x3690000000000000, 0x3690000000000001, 0x7ff8000000000001, 0xfff4000000000000, 0x7ff0000000000001, 0x8000000000000000]
  mapM_ (\d -> p ("rt double2Float " ++ dbits d) (fbits (d2f d))) dsp
  let e = dOf 0x3cb0000000000000
      tri = [(0, 1, 0), (0, -1, 0), (-0, 1, -0), (0, 1, -0), (-0, -1, -0), (1 + e, 1 - e, -1), (1e308, 10, -1e308), (2, 3, 4)]
  mapM_ (\(x, y, z) -> p ("rt fmaDouble " ++ unwords (map dbits [x, y, z])) (unwords (map dbits (fmasD x y z)))) tri
  let ef = fOf 0x33800000
      trf = [(0, 1, 0), (0, -1, 0), (-0, 1, -0), (0, 1, -0), (1 + ef, 1 - ef, -1), (2, 3, 4)] :: [(Float, Float, Float)]
  mapM_ (\(x, y, z) -> p ("rt fmaFloat " ++ unwords (map fbits [x, y, z])) (unwords (map fbits (fmasF x y z)))) trf
  mapM_ (\d -> p ("rt negate/fabs/sqrt " ++ dbits d) (unwords (map dbits (negs d)))) (map dOf [0, 0x8000000000000000, 0x7ff8000000000000, 0xfff8000000000000, 0x4010000000000000])
  mapM_ (\f -> p ("rt negateF/fabsF/sqrtF " ++ fbits f) (unwords (map fbits (negsF f)))) (map fOf [0, 0x80000000, 0x7fc00000, 0xffc00000, 0x40800000])
  p "lit double2Int -2.9" (show (I# (double2Int# -2.9##)))
  p "lit decodeDouble_2Int 0.0" (case decodeDouble_2Int# 0.0## of (# s, h, l, x #) -> show (I# s, W# h, W# l, I# x))
  p "lit decodeDouble_2Int -0.0" (case decodeDouble_2Int# (negateDouble# 0.0##) of (# s, h, l, x #) -> show (I# s, W# h, W# l, I# x))
  p "lit float2Double 0.1" (dbits (D# (float2Double# 0.1#)))
  p "lit double2Float 1e39" (fbits (F# (double2Float# 1e39##)))
  p "lit fmaddDouble 0 -1 0" (dbits (D# (fmaddDouble# 0.0## -1.0## 0.0##)))
  p "lit fnmsubDouble 0 1 0" (dbits (D# (fnmsubDouble# 0.0## 1.0## 0.0##)))
  p "lit negateDouble 0" (dbits (D# (negateDouble# 0.0##)))
