{-# LANGUAGE DataKinds, DeriveGeneric, GHCForeignImportPrim, MagicHash, TypeFamilies, UnboxedTuples, UnliftedFFITypes #-}
{-# OPTIONS_GHC -Wno-missing-signatures #-}
-- | CR8 between managed worlds (doc/core/SPEC.md §36.25): the Haskell side of the program quintet, over the typed edge of Bound.hs,
-- compiled to STG by the pinned GHC (bin/lib/core/bound-hs-stg), run by hsi (composed) or by corehs's evaluator from its lowered
-- units in quintet.core (core). Scheme's side calls hs_main, which runs the rows, and at the end hs_finish. The bound.NAME
-- primitives are its imports; the hs_ values are the others' imports from it (hs_inc C's export).
module Quintet where

import Bound
import Control.Concurrent
import Control.Concurrent.STM (atomically)
import Control.Exception
import Control.Monad (void)
import Data.Array.Byte (ByteArray)
import Data.Char (toLower)
import Data.IORef
import Data.Int (Int64, Int8)
import qualified Data.Text as T
import Data.Word (Word64)
import GHC.Conc (unsafeIOToSTM)
import GHC.Exts (Int (..), Int#, catch#, fromList, (+#), (-#))
import GHC.Float (castFloatToWord32, castWord32ToFloat)
import GHC.Generics (Generic)
import GHC.IO (IO (..), unIO)
import System.Exit
import System.IO.Unsafe (unsafePerformIO)
import System.Mem (performGC)
import System.Mem.StableName (eqStableName, makeStableName)

-- | A value of every type that crosses.
type Turned = ((Int, Bool, Double), (String, ByteArray), [Int], Int -> IO Int)

-- | An enum, and records of the interface's: their names, order and count are these declarations' own (Bound.hs's Shape).
data Color = Red | Green | Blue deriving (Show, Eq, Enum, Bounded, Generic)
instance Edge Color
data Point = Point { px :: Int, py :: Int } deriving (Show, Generic)
instance Edge Point where named = drop 1
-- | A value of every type of doc/core/SPEC.md §36.28.
data Mix = Mix { mN :: Word64, mX :: Float, mC :: Char, mO :: Maybe String, mR :: Either String Int, mE :: Color, mP :: Point, mL :: [Maybe Word64] }
  deriving (Show, Generic)
instance Edge Mix where named = map toLower . drop 1
-- | Handles of OCaml's chips in an option, a list of tuples and a result, all in a record; the same lent.
data Crate = Crate { color :: Color, one :: Maybe (Own "chip"), more :: [(Own "chip", String)], end :: Either String (Own "chip") } deriving Generic
instance Edge Crate
data Loan = Loan { some :: Maybe (Borrow "chip"), rest :: [Borrow "chip"], final :: Either String (Borrow "chip") } deriving Generic
instance Edge Loan
-- | Handles of Haskell's own counters in an option and a result, in a record; the same lent.
data Safe = Safe { sFirst :: Maybe (Give "counter"), sOther :: Either String (Give "counter") } deriving Generic
instance Edge Safe where named = map toLower . drop 1
data Shown = Shown { hFirst :: Maybe (Lend "counter"), hOther :: Either String (Lend "counter") } deriving Generic
instance Edge Shown where named = map toLower . drop 1

-- the imports, each at its Haskell type: held to the signature as the world starts
foreign import prim "bound.scm_show" scm_show# :: Prim
scm_show :: String -> IO ()
scm_show = imported scm_show#
foreign import prim "bound.scm_upcase" scm_upcase# :: Prim
scm_upcase :: T.Text -> IO T.Text
scm_upcase = imported scm_upcase#
foreign import prim "bound.scm_add" scm_add# :: Prim
scm_add :: Integer -> Integer -> IO Integer
scm_add = imported scm_add#
foreign import prim "bound.scm_narrow" scm_narrow# :: Prim
scm_narrow :: Int -> IO Int
scm_narrow = imported scm_narrow#
foreign import prim "bound.scm_apply" scm_apply# :: Prim
scm_apply :: (Int -> IO Int) -> Int -> IO Int
scm_apply = imported scm_apply#
foreign import prim "bound.scm_relay" scm_relay# :: Prim
scm_relay :: (Int -> IO Int) -> Int -> IO Int
scm_relay = imported scm_relay#
foreign import prim "bound.scm_fail" scm_fail# :: Prim
scm_fail :: String -> IO Int
scm_fail = imported scm_fail#
foreign import prim "bound.scm_via" scm_via# :: Prim
scm_via :: Turned -> IO Turned
scm_via = imported scm_via#
foreign import prim "bound.scm_new" scm_new# :: Prim
scm_new :: Int -> IO (Own "tally")
scm_new = imported scm_new#
foreign import prim "bound.scm_plus" scm_plus# :: Prim
scm_plus :: Borrow "tally" -> Int -> IO Int
scm_plus = imported scm_plus#
foreign import prim "bound.drop_tally" drop_tally# :: Prim
drop_tally :: Own "tally" -> IO ()
drop_tally = imported drop_tally#
foreign import prim "bound.scm_count" scm_count# :: Prim
scm_count :: IO Int
scm_count = imported scm_count#
foreign import prim "bound.scm_lend" scm_lend# :: Prim
scm_lend :: IO Int
scm_lend = imported scm_lend#
foreign import prim "bound.scm_home" scm_home# :: Prim
scm_home :: IO Int
scm_home = imported scm_home#
foreign import prim "bound.scm_said" scm_said# :: Prim
scm_said :: (Int -> IO Int) -> Int -> IO String
scm_said = imported scm_said#
foreign import prim "bound.scm_escape" scm_escape# :: Prim
scm_escape :: IO Int
scm_escape = imported scm_escape#
foreign import prim "bound.scm_down" scm_down# :: Prim
scm_down :: Int -> IO Int
scm_down = imported scm_down#
foreign import prim "bound.scm_keep" scm_keep# :: Prim
scm_keep :: (Int -> IO Int) -> IO ()
scm_keep = imported scm_keep#
foreign import prim "bound.scm_call_kept" scm_call_kept# :: Prim
scm_call_kept :: Int -> IO Int
scm_call_kept = imported scm_call_kept#
foreign import prim "bound.ml_succ" ml_succ# :: Prim
ml_succ :: Integer -> IO Integer
ml_succ = imported ml_succ#
foreign import prim "bound.ml_calls" ml_calls# :: Prim
ml_calls :: IO Int
ml_calls = imported ml_calls#
foreign import prim "bound.ml_big" ml_big# :: Prim
ml_big :: IO Int
ml_big = imported ml_big#
foreign import prim "bound.ml_half" ml_half# :: Prim
ml_half :: Int -> IO Double
ml_half = imported ml_half#
foreign import prim "bound.ml_echo" ml_echo# :: Prim
ml_echo :: String -> IO String
ml_echo = imported ml_echo#
foreign import prim "bound.ml_sum" ml_sum# :: Prim
ml_sum :: [Int] -> IO Int
ml_sum = imported ml_sum#
foreign import prim "bound.ml_via" ml_via# :: Prim
ml_via :: Turned -> IO Turned
ml_via = imported ml_via#
foreign import prim "bound.ml_map" ml_map# :: Prim
ml_map :: (Int -> IO Int) -> [Int] -> IO [Int]
ml_map = imported ml_map#
foreign import prim "bound.ml_adder" ml_adder# :: Prim
ml_adder :: Int -> IO (Int -> IO Int)
ml_adder = imported ml_adder#
foreign import prim "bound.ml_same" ml_same# :: Prim
ml_same :: (Int -> IO Int) -> IO (Int -> IO Int)
ml_same = imported ml_same#
foreign import prim "bound.ml_apply" ml_apply# :: Prim
ml_apply :: (Int -> IO Int) -> Int -> IO Int
ml_apply = imported ml_apply#
foreign import prim "bound.ml_call_hs" ml_call_hs# :: Prim
ml_call_hs :: Int -> IO Int
ml_call_hs = imported ml_call_hs#
foreign import prim "bound.ml_div" ml_div# :: Prim
ml_div :: Int -> Int -> IO Int
ml_div = imported ml_div#
foreign import prim "bound.ml_guard" ml_guard# :: Prim
ml_guard :: (Int -> IO Int) -> Int -> IO Int
ml_guard = imported ml_guard#
foreign import prim "bound.ml_any" ml_any# :: Prim
ml_any :: (Int -> IO Int) -> Int -> IO Int
ml_any = imported ml_any#
foreign import prim "bound.ml_exit" ml_exit# :: Prim
ml_exit :: Int -> IO Int
ml_exit = imported ml_exit#
foreign import prim "bound.ml_lazy" ml_lazy# :: Prim
ml_lazy :: Int -> IO Int
ml_lazy = imported ml_lazy#
foreign import prim "bound.ml_new" ml_new# :: Prim
ml_new :: Int -> IO (Own "box")
ml_new = imported ml_new#
foreign import prim "bound.ml_plus" ml_plus# :: Prim
ml_plus :: Borrow "box" -> Int -> IO Int
ml_plus = imported ml_plus#
foreign import prim "bound.drop_box" drop_box# :: Prim
drop_box :: Own "box" -> IO ()
drop_box = imported drop_box#
foreign import prim "bound.ml_count" ml_count# :: Prim
ml_count :: IO Int
ml_count = imported ml_count#
foreign import prim "bound.ml_hold" ml_hold# :: Prim
ml_hold :: (Int -> IO Int) -> IO (Own "holder")
ml_hold = imported ml_hold#
foreign import prim "bound.ml_held" ml_held# :: Prim
ml_held :: Borrow "holder" -> Int -> IO Int
ml_held = imported ml_held#
foreign import prim "bound.drop_holder" drop_holder# :: Prim
drop_holder :: Own "holder" -> IO ()
drop_holder = imported drop_holder#
foreign import prim "bound.js_early" js_early# :: Prim
js_early :: IO String
js_early = imported js_early#
foreign import prim "bound.js_grin" js_grin# :: Prim
js_grin :: IO String
js_grin = imported js_grin#
foreign import prim "bound.js_lone" js_lone# :: Prim
js_lone :: IO String
js_lone = imported js_lone#
foreign import prim "bound.js_echo" js_echo# :: Prim
js_echo :: T.Text -> IO String
js_echo = imported js_echo#
foreign import prim "bound.js_relay" js_relay# :: Prim
js_relay :: (Int -> IO Int) -> Int -> IO Int
js_relay = imported js_relay#
foreign import prim "bound.js_fail" js_fail# :: Prim
js_fail :: String -> IO Int
js_fail = imported js_fail#
foreign import prim "bound.js_call_hs" js_call_hs# :: Prim
js_call_hs :: Int -> IO Int
js_call_hs = imported js_call_hs#
foreign import prim "bound.js_any" js_any# :: Prim
js_any :: (Int -> IO Int) -> Int -> IO Int
js_any = imported js_any#
foreign import prim "bound.js_via" js_via# :: Prim
js_via :: Turned -> IO Turned
js_via = imported js_via#
foreign import prim "bound.js_new" js_new# :: Prim
js_new :: Int -> IO (Own "pad")
js_new = imported js_new#
foreign import prim "bound.js_plus" js_plus# :: Prim
js_plus :: Borrow "pad" -> Int -> IO Int
js_plus = imported js_plus#
foreign import prim "bound.drop_pad" drop_pad# :: Prim
drop_pad :: Own "pad" -> IO ()
drop_pad = imported drop_pad#
foreign import prim "bound.js_count" js_count# :: Prim
js_count :: IO Int
js_count = imported js_count#
foreign import prim "bound.py_call_hs" py_call_hs# :: Prim
py_call_hs :: Int -> IO Int
py_call_hs = imported py_call_hs#
foreign import prim "bound.py_relay" py_relay# :: Prim
py_relay :: (Int -> IO Int) -> Int -> IO Int
py_relay = imported py_relay#
foreign import prim "bound.py_fail" py_fail# :: Prim
py_fail :: String -> IO Int
py_fail = imported py_fail#
foreign import prim "bound.py_any" py_any# :: Prim
py_any :: (Int -> IO Int) -> Int -> IO Int
py_any = imported py_any#
foreign import prim "bound.py_via" py_via# :: Prim
py_via :: Turned -> IO Turned
py_via = imported py_via#
foreign import prim "bound.py_new" py_new# :: Prim
py_new :: Int -> IO (Own "slate")
py_new = imported py_new#
foreign import prim "bound.py_plus" py_plus# :: Prim
py_plus :: Borrow "slate" -> Int -> IO Int
py_plus = imported py_plus#
foreign import prim "bound.drop_slate" drop_slate# :: Prim
drop_slate :: Own "slate" -> IO ()
drop_slate = imported drop_slate#
foreign import prim "bound.py_count" py_count# :: Prim
py_count :: IO Int
py_count = imported py_count#
foreign import prim "bound.scm_lent" scm_lent# :: Prim
scm_lent :: Lend "counter" -> IO Int
scm_lent = imported scm_lent#
foreign import prim "bound.scm_lent_gc" scm_lent_gc# :: Prim
scm_lent_gc :: Lend "counter" -> IO Int
scm_lent_gc = imported scm_lent_gc#
foreign import prim "bound.ml_lent" ml_lent# :: Prim
ml_lent :: Lend "counter" -> IO Int
ml_lent = imported ml_lent#
foreign import prim "bound.js_lent" js_lent# :: Prim
js_lent :: Lend "counter" -> IO Int
js_lent = imported js_lent#
foreign import prim "bound.py_lent" py_lent# :: Prim
py_lent :: Lend "counter" -> IO Int
py_lent = imported py_lent#
foreign import prim "bound.c_twice" c_twice# :: Prim
c_twice :: Int -> IO Int
c_twice = imported c_twice#
foreign import prim "bound.c_scale" c_scale# :: Prim
c_scale :: Int -> Double -> IO Double
c_scale = imported c_scale#
foreign import prim "bound.c_sum" c_sum# :: Prim
c_sum :: ByteArray -> IO Int
c_sum = imported c_sum#
foreign import prim "bound.ml_mix" ml_mix# :: Prim
ml_mix :: Mix -> IO Mix
ml_mix = imported ml_mix#
foreign import prim "bound.scm_mix" scm_mix# :: Prim
scm_mix :: Mix -> IO Mix
scm_mix = imported scm_mix#
foreign import prim "bound.js_mix" js_mix# :: Prim
js_mix :: Mix -> IO Mix
js_mix = imported js_mix#
foreign import prim "bound.py_mix" py_mix# :: Prim
py_mix :: Mix -> IO Mix
py_mix = imported py_mix#
foreign import prim "bound.ml_div2" ml_div2# :: Prim
ml_div2 :: Int -> Int -> IO (Int, String)
ml_div2 = imported ml_div2#
foreign import prim "bound.scm_div2" scm_div2# :: Prim
scm_div2 :: Int -> Int -> IO (Int, String)
scm_div2 = imported scm_div2#
foreign import prim "bound.js_div2" js_div2# :: Prim
js_div2 :: Int -> Int -> IO (Int, String)
js_div2 = imported js_div2#
foreign import prim "bound.py_div2" py_div2# :: Prim
py_div2 :: Int -> Int -> IO (Int, String)
py_div2 = imported py_div2#
foreign import prim "bound.ml_swap2" ml_swap2# :: Prim
ml_swap2 :: (Int -> IO (Int, Int), Int) -> IO (Int -> IO (Int, Int))
ml_swap2 = imported ml_swap2#
foreign import prim "bound.scm_u64" scm_u64# :: Prim
scm_u64 :: Word -> IO Word
scm_u64 = imported scm_u64#
foreign import prim "bound.scm_f32" scm_f32# :: Prim
scm_f32 :: Float -> IO Float
scm_f32 = imported scm_f32#
foreign import prim "bound.ml_f32" ml_f32# :: Prim
ml_f32 :: Float -> IO Float
ml_f32 = imported ml_f32#
foreign import prim "bound.ml_char" ml_char# :: Prim
ml_char :: Char -> IO Char
ml_char = imported ml_char#
foreign import prim "bound.ml_opt2" ml_opt2# :: Prim
ml_opt2 :: Maybe (Maybe Int) -> IO (Maybe (Maybe Int))
ml_opt2 = imported ml_opt2#
foreign import prim "bound.ml_unit" ml_unit# :: Prim
ml_unit :: Either () (Maybe ()) -> IO (Either () (Maybe ()))
ml_unit = imported ml_unit#
foreign import prim "bound.ml_crate" ml_crate# :: Prim
ml_crate :: Int -> IO Crate
ml_crate = imported ml_crate#
foreign import prim "bound.ml_loan" ml_loan# :: Prim
ml_loan :: Loan -> IO Int
ml_loan = imported ml_loan#
foreign import prim "bound.ml_labelled" ml_labelled# :: Prim
ml_labelled :: Int -> IO [(Own "chip", T.Text)]
ml_labelled = imported ml_labelled#
foreign import prim "bound.ml_chips_after" ml_chips_after# :: Prim
ml_chips_after :: (Int -> IO Int) -> Int -> IO [Own "chip"]
ml_chips_after = imported ml_chips_after#
foreign import prim "bound.ml_chips_freed" ml_chips_freed# :: Prim
ml_chips_freed :: IO Int
ml_chips_freed = imported ml_chips_freed#
foreign import prim "bound.drop_chip" drop_chip# :: Prim
drop_chip :: Own "chip" -> IO ()
drop_chip = imported drop_chip#
foreign import prim "bound.ml_counters_sum" ml_counters_sum# :: Prim
ml_counters_sum :: [(Lend "counter", Int)] -> IO Int
ml_counters_sum = imported ml_counters_sum#
foreign import prim "bound.ml_counters" ml_counters# :: Prim
ml_counters :: Int -> IO (Either String Int)
ml_counters = imported ml_counters#
foreign import prim "bound.js_counters" js_counters# :: Prim
js_counters :: Int -> IO (Either String Int)
js_counters = imported js_counters#
foreign import prim "bound.scm_counters" scm_counters# :: Prim
scm_counters :: Int -> IO (Either String Int)
scm_counters = imported scm_counters#
foreign import prim "bound.py_counters" py_counters# :: Prim
py_counters :: Int -> IO (Either String Int)
py_counters = imported py_counters#
foreign import prim "bound.scm_safe" scm_safe# :: Prim
scm_safe :: Int -> IO Int
scm_safe = imported scm_safe#
foreign import prim "bound.py_safe" py_safe# :: Prim
py_safe :: Int -> IO Int
py_safe = imported py_safe#
foreign import prim "bound.ml_tags" ml_tags# :: Prim
ml_tags :: Int -> IO (Either String Int)
ml_tags = imported ml_tags#
foreign import prim "bound.c_u64" c_u64# :: Prim
c_u64 :: Word64 -> Int -> IO Word64
c_u64 = imported c_u64#
-- at another Haskell type of the same interface type
ml_labelled_str :: Int -> IO [(Own "chip", String)]
ml_labelled_str = imported ml_labelled#
js_lone_text :: IO T.Text
js_lone_text = imported js_lone#
ml_same64 :: (Int -> IO Int) -> IO (Int64 -> IO Int64)
ml_same64 = imported ml_same#

-- a resource of Haskell's: a counter
type instance Obj "counter" = IORef Int
counter :: Lend "counter" -> IORef Int
counter (Lend r) = r
hs_new = exported ((\n -> Give <$> newIORef n) :: Int -> IO (Give "counter"))
hs_plus = exported ((\c k -> do { modifyIORef' (counter c) (+ k); readIORef (counter c) }) :: Lend "counter" -> Int -> IO Int)
hs_free = exported ((\c -> do { n <- readIORef (counter c); scm_show ("counter freed at " ++ show n) }) :: Lend "counter" -> IO ())

-- what the others call
square :: Int -> IO Int
square x = pure (x * x)
hs_square = exported square
hs_inc = exported ((\x -> if x < 0 then throwIO (userError ("negative " ++ show x)) else pure (x + 1)) :: Int -> IO Int)
hs_narrow = exported ((\x -> pure (x + x)) :: Int8 -> IO Int8)
hs_turn = exported turn
hs_lazy = exported ((\n -> pure [n, n + 1, error "the third"]) :: Int -> IO [Int])
hs_collect = exported (do { performGC; yield } :: IO ())
hs_apply = exported (id :: (Int -> IO Int) -> Int -> IO Int)
hs_map = exported (mapM :: (Int -> IO Int) -> [Int] -> IO [Int])
hs_rethrow = exported ((\f -> f 0 `catch` (\e -> throwIO (e :: ForeignError))) :: (Int -> IO Int) -> IO Int)
hs_down = exported ((\n -> if n == 0 then pure 0 else (+ 1) <$> scm_down (n - 1)) :: Int -> IO Int)
hs_hold_tally = exported ((\t -> do { writeIORef kept (Just t); _ <- scm_plus t 1; throwIO (userError "after one") }) :: Borrow "tally" -> IO Int)
-- what only the module's own code reaches (doc/core/SPEC.md §36.34, the faults no-blackhole, catch-twice and no-depth): a thunk that
-- needs itself, by its own thread (0) or by a callback while its evaluation is out in Scheme (1); its code run a third
-- time gives 2 (the yield is where GHC marks the thunk being entered, so that its answer is <<loop>> too)
hs_itself = exported ((\n -> do
  r <- newIORef 0
  let again f = if n == 0 then f 0 else scm_apply f 0
      x = unsafePerformIO (do { k <- readIORef r; writeIORef r (k + 1); yield; if k < 2 then again (\_ -> evaluate x) else pure k })
  pure x) :: Int -> IO Int)
-- a catch# of the module's own, its handler seen by Scheme, with the addition's frame under it
hs_handled = exported ((\n -> (+ 1) <$> IO (catch# (unIO (if n < 0 then throwIO (userError "in a catch#") else pure n))
  (\e -> unIO (7 <$ scm_show ("the handler: " ++ displayException (e :: SomeException)))))) :: Int -> IO Int)
-- two functions that call each other in tail position, past the depth compiled code may nest: n + ... + 1; below 0 without an end,
-- in a thread that is killed: -1
hs_climb = exported ((\n -> if n >= 0 then evaluate (climb n) else do
  v <- newEmptyMVar
  t <- forkIO ((evaluate (climb n) >>= putMVar v) `catch` (\e -> putMVar v (case e of { ThreadKilled -> -1; _ -> -2 })))
  yield
  killThread t
  takeMVar v) :: Int -> IO Int)
climb :: Int -> Int
climb (I# n) = I# (left n 0#)
left, right :: Int# -> Int# -> Int#
{-# NOINLINE left #-} -- else GHC writes left into right, one loop
{-# NOINLINE right #-}
left k a = case k of { 0# -> a; _ -> right (k -# 1#) (a +# k) }
right k a = case k of { 0# -> a; _ -> left (k -# 1#) (a +# k) }

-- of the types of doc/core/SPEC.md §36.28
hs_mix = exported mix
hs_divmod = exported ((\a b -> pure (a `divMod` b)) :: Int -> Int -> IO (Int, Int))
hs_u64 = exported ((\n -> pure (n + 1)) :: Word64 -> IO Word64)
hs_f32 = exported ((\x -> pure (x / 2)) :: Float -> IO Float)
hs_char = exported ((\c -> pure (succ c)) :: Char -> IO Char)
hs_opt2 = exported ((\o -> pure (case o of { Nothing -> Just Nothing; Just Nothing -> Just (Just 7); Just (Just _) -> Nothing })) :: Maybe (Maybe Int) -> IO (Maybe (Maybe Int)))
hs_unit = exported ((\r -> pure (case r of { Left () -> Right Nothing; Right Nothing -> Right (Just ()); Right (Just ()) -> Left () })) :: Either () (Maybe ()) -> IO (Either () (Maybe ())))
-- n counters, each with its number, the third's too big for the others' integers; none asked for: one, twice
hs_counters = exported ((\n -> if n == 0
  then do { r <- newIORef 1; pure [(Give r, 1), (Give r, 2)] }
  else mapM (\k -> do { r <- newIORef k; pure (Give r, if k == 3 then 2 ^ (62 :: Int) else k) }) [1 .. n]) :: Int -> IO [(Give "counter", Int)])
hs_counters_sum = exported ((fmap sum . mapM (readIORef . counter)) :: [Lend "counter"] -> IO Int)
-- a counter of n and one of n + 1; none for 0
hs_safe = exported ((\n -> if n == 0 then pure (Safe Nothing (Left "empty"))
  else do { r <- newIORef n; s <- newIORef (n + 1); pure (Safe (Just (Give r)) (Right (Give s))) }) :: Int -> IO Safe)
hs_safe_sum = exported ((\s -> (+) <$> maybe (pure 0) (readIORef . counter) (hFirst s) <*> either (pure . length) (readIORef . counter) (hOther s)) :: Shown -> IO Int)
-- a resource whose objects are a data type's values, some over something mutable; two of them by n: apart over one list, one value
-- twice, apart over one IORef alone, one value over an IORef twice, apart over one IORef and a number, one number's twice
data Tag = Tag [Int] | Cell (IORef Int) | Pair (IORef Int) Int | Fd !Int
type instance Obj "tag" = Tag
hs_tags = exported ((\n -> do
  r <- newIORef n
  let { shared = [1, 2]; t = Tag shared; p = Pair r 1; f = Fd 5 }
  pure (map Give (case n of { 0 -> [Tag shared, Tag shared]; 1 -> [t, t]; 2 -> [Cell r, Cell r]; 3 -> [p, p]; 4 -> [Pair r 1, Pair r 2]; _ -> [f, f] }))) :: Int -> IO [Give "tag"])
hs_tag_free = exported ((\(Lend t) -> scm_show (case t of
  { Tag l -> "tag " ++ show l; Cell _ -> "cell"; Pair _ k -> "pair " ++ show k; Fd k -> "fd " ++ show k } ++ " freed")) :: Lend "tag" -> IO ())

mix :: Mix -> IO Mix
mix v = pure Mix
  { mN = mN v + 1, mX = mX v / 2, mC = succ (mC v)
  , mO = case mO v of { Nothing -> Just "h"; Just "" -> Nothing; Just s -> Just (s ++ "h") }
  , mR = case mR v of { Right 13 -> Left (error "a result's error field"); Right n -> Left ("was " ++ show n); Left s -> Right (length s) }
  , mE = if mE v == maxBound then minBound else succ (mE v)
  , mP = Point { px = py (mP v), py = px (mP v) + 1 }, mL = Just 0 : mL v }

turn :: Turned -> IO Turned
turn ((n, b, d), (s, y), l, f) = pure ((n + 10, not b, d / 4), (s ++ "h", y <> fromList [0]), n : l, \x -> (+ 1) <$> f x)

kept :: IORef (Maybe (Borrow "tally"))
kept = unsafePerformIO (newIORef Nothing)
{-# NOINLINE kept #-}

-- a row's text through Scheme's display: one output stream for every world
row :: Show a => IO a -> IO ()
row io = caught (show <$> io) >>= scm_show

-- the text, or what was raised: another world's error by its world and text, Haskell's own by its text
caught :: IO String -> IO String
caught io = (io >>= \s -> s <$ evaluate (length s)) `catches`
  [ Handler (\e -> pure ("caught " ++ foreignWorld e ++ "'s: " ++ foreignText e))
  , Handler (\e -> pure ("raised " ++ (case e of ErrorCall s -> s)))
  , Handler (\e -> pure ("raised " ++ displayException (e :: SomeException))) ]

newtype Mine = Mine (IORef Int)
instance Show Mine where show _ = "Mine"
instance Exception Mine
data Odd = Odd
instance Show Odd where show _ = error "in show"
instance Exception Odd
data Asks = Asks
instance Show Asks where show _ = unsafePerformIO (show <$> ml_succ 1)
instance Exception Asks

hs_main = exported rows
-- under JavaScript's and OCaml's frames, whose handlers catch every error; Haskell's own finally runs
hs_finish = exported finish
finish :: Int -> IO Int
finish = js_any (\x -> ml_any (\y -> exitWith (ExitFailure y)) x `finally` scm_show "the finally of the exit's own frames")

rows :: IO ()
rows = do
  row js_early
  -- every type, each way, for each managed world
  let via f = row (do
        ((n, b, d), (s, y), l, g) <- f ((1, True, 1.5), ("λ", fromList [255]), [5, 6], \x -> pure (x * 3))
        r <- g 1
        pure ((n, b, d), (s, y), l, r))
  mapM_ via [scm_via, ml_via, js_via, py_via]
  row (c_twice 5)
  row (c_scale 3 1.5)
  row (c_sum (fromList [1, 2, 255]))
  row (c_twice (-1))
  -- a resource of each world's, and Haskell's counter used by each
  row (do { h <- scm_new 1; a <- scm_plus (borrow h) 2; drop_tally h; pure a })
  row (do { h <- ml_new 1; a <- ml_plus (borrow h) 2; drop_box h; pure a })
  row (do { h <- js_new 1; a <- js_plus (borrow h) 2; drop_pad h; pure a })
  row (do { h <- py_new 1; a <- py_plus (borrow h) 2; drop_slate h; pure a })
  mapM_ row [scm_count, ml_count, js_count, py_count]
  -- a counter lent to each for one call, which adds 5 to it: the object is Haskell's all along
  row (mapM (\f -> do { r <- newIORef 1; a <- f (Lend r); b <- readIORef r; pure (a, b) }) [scm_lent, ml_lent, js_lent, py_lent])
  -- a lent object nothing of Haskell's holds any more, through a collection inside the call: not finalized before its return
  gone <- newIORef False
  row (do { r <- newIORef 1; _ <- mkWeakIORef r (writeIORef gone True); a <- scm_lent_gc (Lend r); g <- readIORef gone; pure (a, g) })
  performGC
  yield
  row (readIORef gone)
  -- integers
  row (ml_succ 41)
  row (ml_succ (2 ^ (62 :: Int)))
  row (ml_succ (2 ^ (63 :: Int)))
  row ml_big
  row (scm_add (2 ^ (63 :: Int) - 1) 0)
  row (scm_add (2 ^ (63 :: Int) - 1) 1)
  row (scm_narrow 100)
  row (scm_narrow 200)
  row (ml_half 3)
  -- the types of doc/core/SPEC.md §36.28: every one each way, for each managed world
  let v1 = Mix { mN = 41, mX = 1.5, mC = 'λ', mO = Nothing, mR = Right 7, mE = Blue, mP = Point 1 5, mL = [Nothing] }
      v2 = Mix { mN = 0, mX = -1 / 0, mC = '\x1f5ff', mO = Just "", mR = Left "abc", mE = Red, mP = Point 3 9, mL = [] }
  mapM_ (\f -> row (f v1) >> row (f v2)) [ml_mix, scm_mix, js_mix, py_mix]
  row (mapM (\f -> f (-7) 2) [ml_div2, scm_div2, js_div2, py_div2])
  row (do { g <- ml_swap2 (\x -> pure (x, x + 1), 2); g 5 })
  row (mapM ml_opt2 [Nothing, Just Nothing, Just (Just 1)])
  row (mapM ml_unit [Left (), Right Nothing, Right (Just ())])
  -- their edges
  row (scm_u64 (maxBound - 2))
  row (scm_u64 (maxBound - 1))
  row (c_u64 (maxBound - 1) 0)
  row (c_u64 (maxBound - 1) 1)
  row (ml_f32 3)
  row (ml_f32 2)
  row (castFloatToWord32 <$> scm_f32 (castWord32ToFloat 0x7fc00001))
  row (scm_f32 (castWord32ToFloat 0x7fa00000))
  mapM_ (row . ml_char) ['a', '\x10fffd', '\xd7fe', '\xd7ff', '\xd800']
  -- settled to the depth of its type: nothing crosses with an error inside it, neither an argument nor a result
  let inside = [ v1 { mO = Just (error "an option's") }, v1 { mR = Left (error "a result's") }, v1 { mE = error "an enum" }
               , v1 { mP = (mP v1) { py = error "a field's" } }, v1 { mL = [Just 1, Just (error "an element's")] }, v1 { mR = Right 13 } ]
  row (mapM (caught . fmap show . ml_mix) inside)
  row (ml_mix v1 { mL = let l = Just 1 : l in l })
  -- handles inside a record, an option, a list's tuples and a result: OCaml's chips had, lent back and dropped
  let chips c = maybe [] pure (one c) ++ map fst (more c) ++ either (const []) pure (end c)
  mapM_ (\n -> row (do
    c <- ml_crate n
    s <- ml_loan (Loan (borrow <$> one c) (borrow . fst <$> more c) (borrow <$> end c))
    mapM_ drop_chip (chips c)
    pure (color c, length (one c), map snd (more c), either id (const "") (end c), s))) [1, 0]
  -- one dropped before it is lent among others: they are lent no longer, and dropped
  row (do
    c <- ml_crate 1
    let l = chips c
    drop_chip (l !! 2)
    s <- caught (show <$> ml_loan (Loan Nothing (map borrow l) (Left "")))
    mapM_ drop_chip (take 2 l ++ drop 3 l)
    pure s)
  -- the third label no Text: the chips are none of Haskell's, and freed; as Strings they are had
  row (length <$> ml_labelled 3)
  row (do { l <- ml_labelled_str 3; mapM_ (drop_chip . fst) l; pure (map snd l) })
  -- an exception that waited for the call's return: the same
  row (do
    me <- myThreadId
    r <- try (ml_chips_after (\x -> do { _ <- forkIO (killThread me); yield; yield; pure x }) 2)
    pure (either (\k -> show (k :: AsyncException)) (show . length) r))
  row ml_chips_freed
  -- Haskell's own counters lent inside a list; one of the numbers beside them no int of OCaml's: none is lent after it
  mapM_ (\big -> row (do
    rs <- mapM newIORef [1, 2]
    s <- caught (show <$> ml_counters_sum (zip (map Lend rs) [5, big]))
    ns <- mapM readIORef rs
    pure (s, ns))) [6, 2 ^ (62 :: Int)]
  -- and given: had by the others, lent back, dropped; the third's number too big for them; the last dropped, then lent; one twice
  mapM_ (row . ml_counters) [2, 3, -2, 0]
  mapM_ (row . js_counters) [2, 3]
  -- text
  row (scm_upcase (T.pack "λx"))
  row (scm_upcase T.empty)
  row ((== "a\xd800 b") <$> ml_echo "a\xd800 b")
  row (ml_echo "x\xd83d\xde00")
  row (map fromEnum <$> js_grin)
  row (map fromEnum <$> js_lone)
  row js_lone_text
  row (map fromEnum <$> js_echo (T.pack "né"))
  -- laziness: forced by the sender, before the call
  n0 <- ml_calls
  row (ml_succ (error "an argument"))
  row (ml_sum [1, 2, error "an element"])
  row (subtract n0 <$> ml_calls)
  row (ml_sum (let xs = 1 : 2 : xs in xs))
  row (ml_sum [1 ..])
  row (ml_sum (takeWhile (< 100) [1 ..]))
  row (ml_lazy 1)
  -- declared pure: once, by who forces it
  let y = unsafePerformIO (ml_succ 1)
  row (pure (y, y))
  row (subtract n0 <$> ml_calls)
  -- functions
  row (ml_map square [1, 2, 3])
  add5 <- ml_adder 5
  row (add5 10)
  row (ml_map add5 [1, 2])
  row (scm_apply add5 1)
  row (do
    f <- evaluate square
    g <- ml_same f
    eqStableName <$> makeStableName f <*> makeStableName g)
  row (do { f <- ml_same64 square; f 7 })
  row ((,,) <$> ml_call_hs 4 <*> js_call_hs 5 <*> py_call_hs 6)
  -- errors
  row (scm_fail "no luck")
  row (js_fail "late")
  row (py_fail "bad")
  row (ml_div 1 0)
  r <- newIORef 7
  row ((False <$ py_relay (\_ -> throwIO (Mine r)) 1) `catch` (\(Mine q) -> pure (q == r)))
  row (ml_guard (\x -> evaluate (x `div` 0)) 1)
  row (ml_guard (\_ -> throwIO Odd) 1)
  row (ml_guard (\_ -> throwIO Asks) 1)
  row (ml_guard (\_ -> throwIO (userError (replicate 300 'e'))) 1)
  row scm_home
  -- handles
  row scm_lend
  row (readIORef kept >>= maybe (pure 0) (\t -> scm_plus t 1))
  row (do { h <- ml_new 7; drop_box h; drop_box h; pure 'x' })
  row (do { h <- ml_new 8; drop_box h; ml_plus (borrow h) 1 })
  -- control: Scheme's escape through Haskell's frames, the depth
  row scm_escape
  row (scm_down 100000)
  row (scm_down 3)
  -- transactions
  row (atomically (unsafeIOToSTM (ml_succ 1)))
  -- a lazy value whose call was refused there, or while an exception's text was read, is put off, not failed
  let p = unsafePerformIO (ml_succ 1)
      msg = unsafePerformIO (show <$> ml_succ 41)
  row (atomically (pure $! p))
  row (pure p)
  row (scm_said (\_ -> throwIO (userError msg)) 1)
  row (pure msg)
  -- what no other row enters of mix and caught: a string there, an exception of Haskell's that is no ErrorCall
  row ((,) <$> (mO <$> mix v1 { mO = Just "x" }) <*> caught (evaluate (show (1 `div` (0 :: Int)))))
  -- threads: one of its own calls out; one runs while a callback does; an exception waits for the return of the call it finds
  row (do { v <- newEmptyMVar; _ <- forkIO (ml_succ 9 >>= putMVar v); takeMVar v })
  row (do
    v <- newEmptyMVar
    w <- newEmptyMVar
    _ <- forkIO (do { x <- takeMVar v; putMVar w (x * 2) })
    scm_apply (\x -> do { putMVar v x; takeMVar w }) 21)
  row (do
    me <- myThreadId
    done <- newIORef False
    e <- try (scm_apply (\x -> do { _ <- forkIO (killThread me); yield; yield; writeIORef done True; pure x }) 1)
    d <- readIORef done
    pure (either (\k -> show (k :: AsyncException)) show e, d))
  row (mask_ (do { _ <- scm_apply (\_ -> do { s <- getMaskingState; scm_show (show s); pure 0 }) 1; getMaskingState }))
  -- what only another world can wake: no deadlock while it holds the function that would
  waits
  performGC
  yield
  row (scm_call_kept 5)
  -- and one nobody can: the call's error
  row (scm_said (\_ -> newEmptyMVar >>= takeMVar) 1)
  -- Haskell's counters given in a list, and in a record's option and result, to Scheme and Python: had, lent back, dropped; one twice
  mapM_ (row . scm_counters) [2, 0]
  mapM_ (row . py_counters) [2, 0]
  mapM_ (row . scm_safe) [1, 0]
  mapM_ (row . py_safe) [1, 0]
  -- what is one object of Haskell's
  mapM_ (row . ml_tags) [0 .. 5]
  putStrLn "Haskell's own stdout, flushed at the program's end"

-- a thread that waits for the closure Scheme keeps, which nothing of Haskell's holds: hsi's collector learns of it, and so that the
-- thread can still be woken, from the world alone
waits :: IO ()
waits = do
  v <- newEmptyMVar
  w <- newEmptyMVar
  writeIORef seed 40
  scm_keep (\x -> do { s <- readIORef seed; putMVar v (x + s); takeMVar w })
  void (forkIO (do
    x <- caught (show <$> takeMVar v)
    scm_show ("woken: " ++ x)
    putMVar w 1))
  yield

seed :: IORef Int
seed = unsafePerformIO (newIORef 0)
{-# NOINLINE seed #-}

-- the runtime controls' (tools/boundrun/quintet.go): called by the program's host once the rows have run
-- another world's end under Haskell's handler of every exception, which cannot stop it; two; one, then a call
hs_exit_via = exported ((\n -> ml_exit n `catch` ignore) :: Int -> IO Int)
hs_exit_twice = exported ((\n -> ml_exit n `catch` (\e -> const (ml_exit (n + 1)) (e :: SomeException))) :: Int -> IO Int)
hs_exit_then_call = exported ((\n -> ml_exit n `catch` (\e -> const (ml_call_hs n) (e :: SomeException))) :: Int -> IO Int)
hs_exit_success = exported ((\_ -> exitSuccess) :: Int -> IO Int)
hs_exit_forked = exported ((\n -> do { v <- newEmptyMVar; _ <- forkIO (void (ml_exit n `catch` ignore) >> putMVar v 5); takeMVar v }) :: Int -> IO Int)
-- the end met by a forked thread while the call's own never waits for it: 1 in looped when that one was left to run on
hs_exit_loop = exported ((\n -> do
  _ <- forkIO (void (ml_exit n))
  let loop :: Int -> IO ()
      loop i = if i == 0 then writeIORef looped 1 else threadDelay 5000 >> loop (i - 1)
  loop 400
  pure 0) :: Int -> IO Int)
hs_looped = exported (readIORef looped :: IO Int)
looped :: IORef Int
looped = unsafePerformIO (newIORef 0)
{-# NOINLINE looped #-}
-- a cycle through Scheme and OCaml, with (1) and without (0) a weak pointer on Haskell's object in it
hs_cycle = exported ((\weak -> do
  r <- newIORef pure
  if weak == 1 then void (mkWeakIORef r (pure ())) else pure ()
  let f x = do { g <- readIORef r; if x > 100 then pure x else g (x + 50) }
  (_, _, _, h) <- scm_via ((1, True, 1), ("", fromList []), [1], f)
  (_, _, _, k) <- ml_via ((1, True, 1), ("", fromList []), [1], h)
  writeIORef r k
  k 1) :: Int -> IO Int)
-- a data type that holds itself, which no interface type is: hs-recursive
newtype Nest = Nest { inside :: Maybe Nest } deriving Generic
instance Edge Nest
hs_nest = exported ((\_ -> pure 0) :: Nest -> IO Int)
-- a resource of OCaml's declared as Haskell's own
type instance Obj "box" = IORef Int
hs_give_box = exported ((\n -> do { Give b <- box_give n; readIORef b }) :: Int -> IO Int)
box_give :: Int -> IO (Give "box")
box_give = imported ml_new#
hs_send_box = exported ((\n -> newIORef n >>= box_drop . Give) :: Int -> IO ())
box_drop :: Give "box" -> IO ()
box_drop = imported drop_box#
-- a call out by the machine itself, once the program has ended: whether it was refused as such
afterEnd :: IO Bool
afterEnd = (False <$ ml_succ 1) `catch` (\e -> evaluate (foreignText e == "bound.import ml_succ: called after the program's end"))
hs_call_ml = exported ((fmap fromInteger . ml_succ . toInteger) :: Int -> IO Int)
hs_make = exported ((\n -> pure (\x -> pure (x + n))) :: Int -> IO (Int -> IO Int))

-- a state only this export reaches: a collection of the machine's constants keeps it
hs_tick = exported ((\n -> do { modifyIORef' ticks (+ n); readIORef ticks }) :: Int -> IO Int)
ticks :: IORef Int
ticks = unsafePerformIO (newIORef 0)
{-# NOINLINE ticks #-}

ignore :: SomeException -> IO Int
ignore e = 0 <$ writeIORef asynchronous (maybe 0 (\(SomeAsyncException _) -> 1) (fromException e))

-- whether the last exception ignored was an asynchronous one, which a handler of errors passes by
hs_asynchronous = exported (readIORef asynchronous :: IO Int)
asynchronous :: IORef Int
asynchronous = unsafePerformIO (newIORef 2)
{-# NOINLINE asynchronous #-}
