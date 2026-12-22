{-# LANGUAGE AllowAmbiguousTypes, BangPatterns, ConstraintKinds, DataKinds, FlexibleContexts, FlexibleInstances, GHCForeignImportPrim, KindSignatures, MagicHash,
             RankNTypes, ScopedTypeVariables, TypeApplications, TypeFamilies, UnboxedTuples, UndecidableInstances, UnliftedFFITypes #-}
-- | The Haskell half of the boundary between managed worlds (doc/core/SPEC.md §36.25): the types that cross ('Edge'), the imports a
-- side declares ('imported') and what it gives out ('exported'). A type is written once, in Haskell; its interface type's text is
-- compared with the program's signature by the world (go/arbace/coreworlds/haskell.ae), so no value is read at another type.
--
-- A value goes out as a /carrier/, forced here to what its type says, by the thread that sends it: every integer an evaluated
-- Int64, a string a 'Str', a list or a tuple a list of carriers, a function a 'Func', a handle or an object itself. A carrier
-- coming in has the same form. The primitives are the world's, by their labels.
module Bound
  ( Edge, Prim, imported, Export, exported
  , Own, Borrow, borrow, Obj, Give (..), Lend (..)
  , ForeignError, foreignWorld, foreignText, ForeignExit
  , enterExport, verdict, raiseForeign, refuse, foreignExit, endCall, kit
  ) where

import Control.Concurrent (myThreadId)
import Control.Exception hiding (TypeError, handle)
import Data.Array.Byte (ByteArray)
import Data.Char (ord)
import Data.Int (Int8, Int16, Int32)
import Data.Kind (Type)
import Data.Text (Text)
import qualified Data.Text
import Data.Typeable
import Data.Word
import GHC.Conc (ThreadId (..))
import GHC.Exts
import GHC.IO (IO (..))
import GHC.Int (Int64 (..))
import GHC.TypeLits (ErrorMessage (..), KnownSymbol, TypeError, symbolVal)
import Numeric (showHex)
import System.Exit (ExitCode)
import Unsafe.Coerce (unsafeCoerce)

-- | An import's primitive: @foreign import prim "bound.NAME" name# :: Prim@, used only as @imported name#@.
type Prim = Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)

foreign import prim "boundary.trap" trap# :: Any -> Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.chars" chars# :: Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.text" text# :: Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.home" home# :: Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.function" function# :: Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.op" op# :: Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.call" call# :: Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.mine" mine# :: Any -> Any -> State# RealWorld -> (# State# RealWorld, Any #)
foreign import prim "boundary.quiet" quiet# :: Any -> State# RealWorld -> (# State# RealWorld, Any #)

-- | A crossing under way, the world's: what a trap names.
newtype Op = Op Any

-- | @noValue op what ty@ is the trap for a value that is none of the type ty; with ty empty, @what@ is the whole message.
noValue :: Op -> String -> String -> IO a
noValue (Op !o) what as = do
  what' <- settled what
  as' <- settled as
  unsafeCoerce <$> prim (\w t -> trap# o w t) what' as'

-- | The list, its cells and elements evaluated: what the world reads runs no code of Haskell's.
settled :: [a] -> IO [a]
settled xs = xs <$ evaluate (foldr seq () xs)

ret :: a -> IO Any
ret !x = let !c = unsafeCoerce x in pure c

-- | A primitive of the world's on two values, each evaluated: the world runs no code of Haskell's to read them.
prim :: Prim -> a -> b -> IO Any
prim p !x !y = let { !a = unsafeCoerce x; !b = unsafeCoerce y } in IO (\s -> p a b s)

-- | A type that crosses: its interface type's text, a value to its carrier (forced), a carrier to a value.
class Typeable a => Edge a where
  ty :: String
  put :: Op -> a -> IO Any
  get :: Op -> Any -> IO a

-- integers: every carrier an Int64
int :: Integral a => a -> IO Any
int n = ret (fromIntegral n :: Int64)

unint :: Num a => Any -> IO a
unint c = case unsafeCoerce c of (n :: Int64) -> evaluate (fromIntegral n)

instance Edge Int where
  ty = "s64"
  put _ (I# n) = ret (I64# (intToInt64# n))
  get _ c = case unsafeCoerce c of I64# n -> pure (I# (int64ToInt# n))
instance Edge Int64 where { ty = "s64"; put _ = ret; get _ c = evaluate (unsafeCoerce c) }
instance Edge Int8 where { ty = "s8"; put _ = int; get _ = unint }
instance Edge Int16 where { ty = "s16"; put _ = int; get _ = unint }
instance Edge Int32 where { ty = "s32"; put _ = int; get _ = unint }
instance Edge Word8 where { ty = "u8"; put _ = int; get _ = unint }
instance Edge Word16 where { ty = "u16"; put _ = int; get _ = unint }
instance Edge Word32 where { ty = "u32"; put _ = int; get _ = unint }
-- | Never wrapped: past s64 the trap.
instance Edge Integer where
  ty = "s64"
  put op !n
    | n < toInteger (minBound :: Int64) || n > toInteger (maxBound :: Int64) = noValue op (take 200 (show n)) "s64"
    | otherwise = int n
  get _ = unint

instance Edge Bool where { ty = "bool"; put _ = ret; get _ c = evaluate (unsafeCoerce c) }
instance Edge Double where { ty = "f64"; put _ = ret; get _ c = evaluate (unsafeCoerce c) }
instance Edge ByteArray where { ty = "bytes"; put _ = ret; get _ c = evaluate (unsafeCoerce c) }

-- | A string's carrier: Haskell's characters, a Text, or the world's own text (made into either where it is read).
data Str = Chars [Char] | Txt Text | Raw Any

instance {-# OVERLAPPING #-} Edge [Char] where
  ty = "string"
  put op s = do
    n <- spine op "string" s
    pairs 0 s
    n `seq` ret (Chars s)
    where
      pairs :: Int -> [Char] -> IO ()
      pairs !i (a : r)
        | a >= '\xd800' && a < '\xdc00', b : _ <- r, b >= '\xdc00' && b < '\xe000' =
            noValue op (joined i a b) ""
        | otherwise = pairs (i + 1) r
      pairs _ [] = pure ()
      joined i a b = "hs's String has U+" ++ hex a ++ " U+" ++ hex b ++ " at index " ++ show i
                  ++ ", a surrogate pair of two Chars: no WTF-8 text holds it"
      hex c = map up (showHex (ord c) "")
      up c = if c >= 'a' then toEnum (ord c - 32) else c
  get _ c = case unsafeCoerce c of
    Chars s -> pure s
    Txt t -> unsafeCoerce <$> prim (\x _ -> chars# x) t ()
    Raw x -> unsafeCoerce <$> prim (\y _ -> chars# y) x ()
-- | Scalar values only: a lone surrogate coming in is the trap, never U+FFFD.
instance Edge Text where
  ty = "string"
  put _ !t = ret (Txt t)
  get (Op !o) c = case unsafeCoerce c of
    Txt t -> pure t
    Chars x -> unsafeCoerce <$> prim (\p y -> text# p y) o x
    Raw x -> unsafeCoerce <$> prim (\p y -> text# p y) o x

-- | The most elements a list or a string may have (doc/core/SPEC.md §36.26, CR8-H3).
most :: Int
most = 1048576

-- | The length of a list, its cells forced: one that holds itself (Brent's search by the cells' identity) or is longer than 'most'
-- is the trap.
spine :: Op -> String -> [a] -> IO Int
spine op t xs0 = go 0 1 1 xs0 xs0
  where
    go :: Int -> Int -> Int -> [a] -> [a] -> IO Int
    go !n !lam !power slow l = case l of
      [] -> pure n
      _ : r
        | n >= most -> noValue op ("hs's " ++ kind ++ " has more than " ++ show most ++ " elements: no " ++ t) ""
        | otherwise -> case r of
            !r' | same r' slow -> noValue op ("hs's " ++ kind ++ " holds itself (a cycle): no " ++ t) ""
                | lam == power -> go (n + 1) 1 (power * 2) r' r'
                | otherwise -> go (n + 1) (lam + 1) power slow r'
    same :: [a] -> [a] -> Bool
    same [] _ = False
    same !a !b = isTrue# (reallyUnsafePtrEquality# a b)
    kind = if t == "string" then "String" else "list"

instance {-# OVERLAPPABLE #-} Edge a => Edge [a] where
  ty = "(list " ++ ty @a ++ ")"
  put op xs = do
    _ <- spine op (ty @[a]) xs
    go [] xs
    where go acc [] = ret (reverse acc)
          go acc (x : r) = do { !y <- put op x; go (y : acc) r }
  get op c = go [] (unsafeCoerce c)
    where go acc [] = pure (reverse acc)
          go acc (x : r) = do { !y <- get op x; go (y : acc) r }

-- | Refused by name, at the side's compilation: what has no interface type here (doc/core/SPEC.md §36.25).
type NotYet (what :: Symbol) = (TypeError ('Text what ':<>: 'Text " crosses no edge of Haskell's world yet (doc/core/SPEC.md 36.25)") :: Constraint)
instance (Typeable a, NotYet "Maybe (an option)") => Edge (Maybe a) where { ty = ""; put _ _ = malformed; get _ _ = malformed }
instance (Typeable a, Typeable b, NotYet "Either (a result)") => Edge (Either a b) where { ty = ""; put _ _ = malformed; get _ _ = malformed }
instance NotYet "Char (send a String, or its code as an Int)" => Edge Char where { ty = ""; put _ _ = malformed; get _ _ = malformed }

tuple :: [String] -> String
tuple ts = "(tuple [" ++ unwords ts ++ "])"

instance (Edge a, Edge b) => Edge (a, b) where
  ty = tuple [ty @a, ty @b]
  put op (a, b) = do { !x <- put op a; !y <- put op b; ret [x, y] }
  get op c = case unsafeCoerce c of { [x, y] -> (,) <$> get op x <*> get op y; _ -> malformed }
instance (Edge a, Edge b, Edge c) => Edge (a, b, c) where
  ty = tuple [ty @a, ty @b, ty @c]
  put op (a, b, c) = do { !x <- put op a; !y <- put op b; !z <- put op c; ret [x, y, z] }
  get op v = case unsafeCoerce v of { [x, y, z] -> (,,) <$> get op x <*> get op y <*> get op z; _ -> malformed }
instance (Edge a, Edge b, Edge c, Edge d) => Edge (a, b, c, d) where
  ty = tuple [ty @a, ty @b, ty @c, ty @d]
  put op (a, b, c, d) = do { !x <- put op a; !y <- put op b; !z <- put op c; !w <- put op d; ret [x, y, z, w] }
  get op v = case unsafeCoerce v of
    [x, y, z, w] -> (,,,) <$> get op x <*> get op y <*> get op z <*> get op w
    _ -> malformed

malformed :: a
malformed = errorWithoutStackTrace "Bound: a carrier of another shape"

-- | A handle of another world's resource, made by the boundary only.
newtype Own (r :: Symbol) = Own Any
newtype Borrow (r :: Symbol) = Borrow Any

-- | An own handle lent for a call.
borrow :: Own r -> Borrow r
borrow (Own h) = Borrow h

handle :: String -> String -> String
handle k r = "(" ++ k ++ " " ++ show r ++ ")"

instance KnownSymbol r => Edge (Own r) where
  ty = handle "own" (symbolVal (Proxy @r))
  put _ (Own h) = h `seq` pure h
  get _ c = pure (Own c)
instance KnownSymbol r => Edge (Borrow r) where
  ty = handle "borrow" (symbolVal (Proxy @r))
  put _ (Borrow h) = h `seq` pure h
  get _ c = pure (Borrow c)

-- | A resource of Haskell's own: the type of its objects, given away ('Give') or lent for a call ('Lend').
type family Obj (r :: Symbol) :: Type
newtype Give r = Give (Obj r)
newtype Lend r = Lend (Obj r)

-- | An object of Haskell's own come in; the trap for a handle, another world's resource that the side declares as its own.
mine :: Op -> Any -> IO Any
mine (Op !o) c = prim (\p x -> mine# p x) o c

instance KnownSymbol r => Edge (Give r) where
  ty = handle "own" (symbolVal (Proxy @r))
  put _ (Give x) = ret x
  get op c = Give . unsafeCoerce <$> mine op c
instance KnownSymbol r => Edge (Lend r) where
  ty = handle "borrow" (symbolVal (Proxy @r))
  put _ (Lend x) = ret x
  get op c = Lend . unsafeCoerce <$> mine op c

-- | What Haskell gives out by name: its type's text, forced, and its call with carriers.
data Export = Export String (Op -> [Any] -> IO Any)

-- | A function's carrier: Haskell's own, with its Haskell type and itself, or another world's reference.
data Func = Home TypeRep Any Export | Abroad Any

-- | What is called abroad: the crossing's name and its call with carriers.
data Callee = Callee Op ([Any] -> IO Any)

-- | A function type that crosses: @a -> ... -> IO r@.
class Fn f where
  params :: [String]
  results :: [String]
  -- | the function called with carriers
  enter :: f -> Op -> [Any] -> IO Any
  -- | the function that calls the callee, the carriers of its arguments so far in reverse
  leave :: Callee -> [IO Any] -> f

instance (Edge a, Fn f) => Fn (a -> f) where
  params = ty @a : params @f
  results = results @f
  enter f op (c : cs) = do { x <- get op c; enter (f x) op cs }
  enter _ _ [] = malformed
  leave k@(Callee op _) acc = \x -> leave k (put op x : acc)
instance Res r => Fn (IO r) where
  params = []
  results = resTy @r
  enter io op [] = io >>= putRes op
  enter _ _ _ = malformed
  leave (Callee op call) acc = do
    as <- sequence (reverse acc) >>= settled
    call as >>= getRes op

class Res r where
  resTy :: [String]
  putRes :: Op -> r -> IO Any
  getRes :: Op -> Any -> IO r
instance {-# OVERLAPPING #-} Res () where { resTy = []; putRes _ u = ret u; getRes _ _ = pure () }
instance {-# OVERLAPPABLE #-} Edge r => Res r where { resTy = [ty @r]; putRes = put; getRes = get }

fnTy :: forall f. Fn f => String
fnTy = "(fn [" ++ unwords (params @f) ++ "] [" ++ unwords (results @f) ++ "])"

putFn :: forall f. (Typeable f, Fn f) => f -> IO Any
putFn f0 = do
  f <- evaluate f0
  e <- evaluate (exported f)
  prim (\g m -> home# g m) f (Home (typeRep (Proxy @f)) (unsafeCoerce f) e)

getFn :: forall f. (Typeable f, Fn f) => Op -> Any -> IO f
getFn op c = case unsafeCoerce c of
  Home rep f (Export _ run)
    | rep == typeRep (Proxy @f) -> let !g = unsafeCoerce f in pure g -- itself
    | otherwise -> pure (leave (Callee op (run op)) [])
  Abroad ref -> do
    o <- prim (\r _ -> op# r) ref ()
    f <- evaluate (leave (Callee (Op o) (prim (\r as -> call# r as) ref)) [] :: f)
    unsafeCoerce <$> prim (\g r -> function# g r) f ref

instance (Typeable a, Typeable f, Edge a, Fn f) => Edge (a -> f) where
  ty = fnTy @(a -> f)
  put _ = putFn
  get = getFn
instance (Typeable r, Res r) => Edge (IO r) where
  ty = fnTy @(IO r)
  put _ = putFn
  get = getFn

-- | An import of the program's, at its Haskell type: every argument is forced, then the call made.
imported :: forall f. Fn f => Prim -> f
imported p = leave (Callee (Op o) call) []
  where call = prim p o
        t = fnTy @f
        -- once an import: its type compared with the signature, its operation for the calls and the traps
        o = case prim p (foldr seq (Asked t) t) () of IO q -> case q realWorld# of (# _, r #) -> r

-- | An import asked for its operation, at a type.
data Asked = Asked String

-- | What Haskell gives out: @hs_add = exported (\\x y -> ...)@.
exported :: forall f. Fn f => f -> Export
exported f = foldr seq (Export t (enter f)) t where t = fnTy @f

enterExport :: Export -> Any -> [Any] -> IO Any
enterExport (Export _ run) o as = run (Op o) as

-- | Another world's error (its world "bound": a trap of the boundary's), made by the boundary only; raised out again it is that very
-- error.
data ForeignError = ForeignError String String Any
instance Show ForeignError where showsPrec _ (ForeignError w t _) = showString w . showString "'s: " . showString t
instance Exception ForeignError where displayException (ForeignError _ t _) = t

foreignWorld, foreignText :: ForeignError -> String
foreignWorld (ForeignError w _ _) = w
foreignText (ForeignError _ t _) = t

raiseForeign :: Any -> Any -> Any -> IO a
raiseForeign w t e = foreignError w t e >>= throwIO

foreignError :: Any -> Any -> Any -> IO ForeignError
foreignError w t e = do
  w' <- get (Op e) w
  t' <- get (Op e) t
  pure (ForeignError w' t' e)

-- | A call refused where it is made (an exception's text read, a transaction), its error raised as an asynchronous exception: what
-- is under evaluation is put off, not failed, and goes on with the call (@again@) when it is asked for next.
refuse :: Any -> Any -> Any -> IO Any -> IO Any
refuse w t e again = do
  x <- foreignError w t e
  me <- myThreadId
  throwTo me x
  again

-- | The program ends in another world, under Haskell's frames: an asynchronous exception, so that a handler of errors passes it
-- by; one that takes it does not keep it.
data ForeignExit = ForeignExit
instance Show ForeignExit where show _ = "ForeignExit"
instance Exception ForeignExit where
  toException = asyncExceptionToException
  fromException = asyncExceptionFromException

foreignExit :: IO a
foreignExit = throwIO ForeignExit

-- | The end met by a thread that is not the running call's own (t): that one gets it, when it takes an exception; this one is killed,
-- which forkIO's handler says nothing of.
endCall :: ThreadId# -> IO a
endCall t = throwTo (ThreadId t) ForeignExit >> throwIO ThreadKilled

-- | What an exception that left a call is: another world's error, that world's end, Haskell's own exit, or an error by its text.
data Verdict = Theirs Any | Ending | Exiting | Mine Str

verdict :: SomeException -> IO Any
verdict e
  | Just (ForeignError _ _ o) <- fromException e = ret (Theirs o)
  | Just ForeignExit <- fromException e = ret Ending
  | Just (_ :: ExitCode) <- fromException e = ret Exiting
  | otherwise = do
      _ <- prim (\u _ -> quiet# u) () ()
      name <- pure (nameOf e)
      t <- try (cut (displayException' e))
      s <- cut (name ++ ": " ++ either (\e2 -> "(its text raised " ++ nameOf e2 ++ ")") id t)
      ret (Mine (Chars s))
  where
    cut s = let r = take 200 s in evaluate (foldr seq () r) >> pure r
    displayException' (SomeException x) = case cast x of
      Just (SomeAsyncException y) -> displayException y
      Nothing -> displayException x

nameOf :: SomeException -> String
nameOf (SomeException x) = case cast x of
  Just (SomeAsyncException y) -> show (typeOf y)
  Nothing -> show (typeOf x)

-- | A value of each constructor the world makes, by which it knows them.
kit :: [Any]
kit = [ k True, k False, k (0 :: Int64), k (0 :: Double), k 'a', k (mempty :: ByteArray), k (Data.Text.empty), k [()], k ([] :: [()])
      , k (Raw (k ())), k (Abroad (k ())) ]
  where k :: a -> Any
        k = unsafeCoerce
