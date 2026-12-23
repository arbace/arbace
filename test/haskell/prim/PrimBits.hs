{-# LANGUAGE MagicHash, UnboxedTuples #-}
-- hs-prim-1223, family 3: popCnt, clz, ctz, pdep, pext, byteSwap and bitReverse at each width (8, 16, 32, 64 and the Word#
-- one), each given a Word# with bits set above its width (primops.txt.pp: "the 8 low bits" etc.), and the zero argument
-- (clz/ctz of 0 is the width). Each line: the input then the results at widths 8, 16, 32, 64, Word#.
-- "rt": through NOINLINE functions; "lit": literals.
module Main (main) where
import GHC.Exts
import Numeric (showHex)

hx :: Word -> String
hx w = "0x" ++ showHex w ""

{-# NOINLINE popc #-}
popc :: Word -> [Word]
popc (W# a) = [W# (popCnt8# a), W# (popCnt16# a), W# (popCnt32# a), W# (popCnt64# (wordToWord64# a)), W# (popCnt# a)]
{-# NOINLINE clzs #-}
clzs :: Word -> [Word]
clzs (W# a) = [W# (clz8# a), W# (clz16# a), W# (clz32# a), W# (clz64# (wordToWord64# a)), W# (clz# a)]
{-# NOINLINE ctzs #-}
ctzs :: Word -> [Word]
ctzs (W# a) = [W# (ctz8# a), W# (ctz16# a), W# (ctz32# a), W# (ctz64# (wordToWord64# a)), W# (ctz# a)]
-- byteSwap16#/32# and bitReverse8#/16#/32#: primops.txt.pp's defined_bits, the bits above the width undefined, so masked
{-# NOINLINE bsw #-}
bsw :: Word -> [Word]
bsw (W# a) = [W# (byteSwap16# a) `mod` 0x10000, W# (byteSwap32# a) `mod` 0x100000000, W# (word64ToWord# (byteSwap64# (wordToWord64# a))), W# (byteSwap# a)]
{-# NOINLINE brev #-}
brev :: Word -> [Word]
brev (W# a) = [W# (bitReverse8# a) `mod` 0x100, W# (bitReverse16# a) `mod` 0x10000, W# (bitReverse32# a) `mod` 0x100000000, W# (word64ToWord# (bitReverse64# (wordToWord64# a))), W# (bitReverse# a)]
{-# NOINLINE pdeps #-}
pdeps :: Word -> Word -> [Word]
pdeps (W# s) (W# m) = [W# (pdep8# s m), W# (pdep16# s m), W# (pdep32# s m), W# (word64ToWord# (pdep64# (wordToWord64# s) (wordToWord64# m))), W# (pdep# s m)]
{-# NOINLINE pexts #-}
pexts :: Word -> Word -> [Word]
pexts (W# s) (W# m) = [W# (pext8# s m), W# (pext16# s m), W# (pext32# s m), W# (word64ToWord# (pext64# (wordToWord64# s) (wordToWord64# m))), W# (pext# s m)]

p :: String -> [Word] -> IO ()
p tag xs = putStrLn (tag ++ " " ++ unwords (map hx xs))

main :: IO ()
main = do
  let ws = [0, 1, 0x80, 0x1ff, 0x100, 0x8000, 0x1ffff, 0x10000, 0x80000000, 0x1ffffffff, 0x100000000, 0x8000000000000000, 0xffffffffffffffff, 0x123456789abcdef0, 0xf0e1d2c3b4a59687]
  mapM_ (\w -> p ("rt popCnt " ++ hx w) (popc w)) ws
  mapM_ (\w -> p ("rt clz " ++ hx w) (clzs w)) ws
  mapM_ (\w -> p ("rt ctz " ++ hx w) (ctzs w)) ws
  mapM_ (\w -> p ("rt byteSwap16/32/64/W " ++ hx w) (bsw w)) ws
  mapM_ (\w -> p ("rt bitReverse " ++ hx w) (brev w)) ws
  let ms = [(0xff, 0xffffffffffffffff), (0x1ff, 0xa5a5a5a5a5a5a5a5), (0xffffffffffffffff, 0x0f0f0f0f0f0f0f0f), (0x12345, 0xff00ff00ff00ff00), (0xabcdef, 0x1ff), (0xffffffffffffffff, 0x8000000000000001)]
  mapM_ (\(s, m) -> p ("rt pdep " ++ hx s ++ " " ++ hx m) (pdeps s m)) ms
  mapM_ (\(s, m) -> p ("rt pext " ++ hx s ++ " " ++ hx m) (pexts s m)) ms
  p "lit popCnt8 0x1ff" [W# (popCnt8# 0x1ff##)]
  p "lit clz8 0x100" [W# (clz8# 0x100##)]
  p "lit ctz16 0x10000" [W# (ctz16# 0x10000##)]
  p "lit byteSwap16 0x1ffff" [W# (byteSwap16# 0x1ffff##) `mod` 0x10000]
  p "lit bitReverse8 0x1ff" [W# (bitReverse8# 0x1ff##) `mod` 0x100]
  p "lit bitReverse16 0x1ffff" [W# (bitReverse16# 0x1ffff##) `mod` 0x10000]
  p "lit pdep8 0x1ff 0xffff" [W# (pdep8# 0x1ff## 0xffff##)]
  p "lit pext8 0xffff 0x1ff" [W# (pext8# 0xffff## 0x1ff##)]
