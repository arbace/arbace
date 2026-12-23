"""gen.py's printer for Haskell (GHC2021's language at -O0): a block is a do block in IO, an expression pure but for what it binds before.

A pure part stays a thunk, so an exception of its own is raised where it is forced; which of two exceptions one pure expression
raises is the STG's order, the same text on every road.
"""
import random

from funbase import raw
from tree import assigned, walk

PRELUDE = r'''{-# LANGUAGE ScopedTypeVariables, BangPatterns, RankNTypes, ExistentialQuantification #-}
-- made by test/core/diff/managed/gen.py: %s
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
'''
TY = {"I": "Int", "F": "Double", "B": "Bool", "S": "String", "L": "[Int]", "A": "A", "C": "(Int -> IO Int)", "V": "V"}
BIN = {"add": "+", "sub": "-", "mul": "*", "and": ".&.", "or": ".|.", "lt": "<", "le": "<=", "gt": ">", "eq": "==", "ne": "/=", "fless": "<", "fle": "<=",
       "feq": "==", "fne": "/=", "seq": "==", "and2": "&&", "or2": "||", "sapp": "++", "lapp": "++", "cons": ":", "fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/"}
FN = {"neg": "negate", "fneg": "negate", "not": "not", "itof": "itof", "ftoi": "ftoi", "itos": "show", "rev": "reverse", "fabs": "abs", "fsqrt": "sqrt",
      "min": "min", "max": "max", "va": "VA", "vb": "VB", "vn": "VN", "xor": "xor"}
EXITS = ("return", "raise", "break", "continue")


def file(texts, seeds):
    return PRELUDE % f"seeds {seeds[0]} to {seeds[-1]}" + "\n".join(texts) + "\nmain :: IO ()\nmain = do { " + "; ".join(f"program {s} p{s}" for s in seeds) + " }\n"


def exits(b):
    return bool(b) and b[-1][0] in EXITS


def do(ls):
    return ls[0] if len(ls) == 1 else "do { " + ";\n    ".join(ls) + " }"


class Printer:
    def __init__(self, prog):
        self.prog, self.seed = prog, prog["seed"]
        self.r = random.Random(f"print {prog.get('style', self.seed)}")
        self.mut = assigned([prog["tops"], prog["main"]])
        self.nested = self.r.random() < 0.4
        self.top, self.n, self.fn, self.loops, self.esc = set(), 0, None, [], set()
        if not self.nested:
            for s in prog["tops"]:
                self.top |= {s[1]} if s[0] in ("let", "fn") else {f[1] for f in s[1]}

    def p(self, x):
        return self.r.random() < x

    def nm(self, v):
        return f"{v}_{self.seed}" if v in self.top else v

    def tmp(self):
        self.n += 1
        return f"q{self.n}"

    def text(self):
        p, s = self.prog, self.seed
        out = []
        if self.nested:
            b = []
            for x in p["tops"]:
                b += self.stmt(x) if x[0] == "let" else ["let { " + self.defs(x) + " }"]
            return f"p{s} :: IO ()\np{s} = {do(b + self.block(p['main']))}\n"
        for x in p["tops"]:
            if x[0] == "let":
                b, e = self.sub(x[3])
                e = f"unsafePerformIO ({do(b + ['return ' + e])})" if b else e
                v, t = self.nm(x[1]), TY[x[2]]
                out.append(f"{v} :: IORef {t}\n{v} = unsafePerformIO (newIORef ({e}))\n{{-# NOINLINE {v} #-}}" if x[1] in self.mut else f"{v} :: {t}\n{v} = {e}")
            else:
                out.append(self.defs(x, "\n"))
        return "\n".join(out) + f"\np{s} :: IO ()\np{s} = {do(self.block(p['main']))}\n"

    def defs(self, x, sep=";\n"):
        fs = x[1] if x[0] == "fns" else [x]
        return sep.join(f"{self.nm(n)} :: {' -> '.join([TY[t] for _, t in ps] + ['IO ' + TY[ret]])}{sep}{self.nm(n)} {' '.join(self.pat(q, t) for q, t in ps)} = {self.function(ps, ret, b)}"
                        for _, n, ps, ret, b in fs)

    def pat(self, q, t):
        return ("!" if t in "IF" and self.p(0.3) else "") + (q + "'" if q in self.mut else q)

    def function(self, ps, ret, body):
        keep = self.fn, self.loops
        self.n += 1
        self.fn, self.loops = me, _ = self.n, []
        ls = [f"{q} <- newIORef {q}'" for q, _ in ps if q in self.mut] + self.block(body, "fn")
        self.fn, self.loops = keep
        if me in self.esc:
            return f"do {{ r{me} <- newIORef (undefined :: {TY[ret]}); escape {me} ({do(ls)}) (readIORef r{me}) }}"
        return do(ls)

    # -- blocks: a list of a do block's statements, the last one its value
    def block(self, ss, mode=None):
        if not ss:
            return [mode[2] if isinstance(mode, tuple) else "return ()"]
        s, rest = ss[0], ss[1:]
        k = s[0]
        if k == "return":
            if mode == "fn":
                return self.tail(s[1])
            self.esc.add(self.fn)
            b, e = self.sub(s[1])
            return b + [f"writeIORef r{self.fn} ({e})", f"throwIO (Esc {self.fn})"]
        if k == "raise":
            b, e = self.sub(s[2])
            return b + [f"{'throwIO' if self.p(0.7) else 'throw'} ({s[1]} {e})"]
        if k in ("break", "continue"):
            i, me = self.loops[-1]
            if isinstance(mode, tuple) and mode[1] == i:
                return ["return ()"] if k == "break" else [mode[2]]
            me = me if k == "break" else me + 1
            self.esc.add(me)
            return [f"throwIO (Esc {me})"]
        if k == "if":
            b, c = self.sub(s[1])
            if mode is not None and (exits(s[2]) or exits(s[3])):
                x = self.block(s[2] if exits(s[2]) else s[2] + rest, mode)
                y = self.block(s[3] if exits(s[3]) else s[3] + rest, mode)
                return b + [f"if {c} then {do(x)} else {do(y)}"]
            x, y = self.block(s[2]), self.block(s[3])
            return b + [f"when ({c}) ({do(x)})" if not s[3] and self.p(0.5) else f"if {c} then {do(x)} else {do(y)}"] + self.block(rest, mode)
        return self.stmt(s) + self.block(rest, mode)

    def tail(self, e):
        if e[0] == "call":
            b, a = self.args(e[3])
            return b + [" ".join([self.nm(e[2])] + a)]
        if e[0] == "callc":
            b, a = self.args(e[2:])
            return b + [" ".join(a)]
        if e[0] == "lcase":
            b, l = self.sub(e[2])
            return b + [f"case {l} of {{ [] -> {do(self.tail(e[3]))}; ({e[4]} : {e[5]}) -> {do(self.tail(e[6]))} }}"]
        b, x = self.sub(e)
        return b + [f"return $! {x}" if self.p(0.4) else f"return {x}"]

    def stmt(self, s):
        k = s[0]
        if k == "let":
            b, e = self.sub(s[3])
            v, t = s[1], TY[s[2]]
            if v in self.mut:
                return b + [f"{v} <- newIORef ({e} :: {t})"]
            c = self.r.randrange(3)
            return b + ([f"let {{ {v} :: {t}; {v} = {e} }}"] if c < 2 or s[2] in "AC" else [f"{v} <- evaluate ({e} :: {t})"])
        if k == "letfn":
            return ["let { " + self.defs(("fn", s[1], [(s[2], "I")], "I", s[3])) + " }"]
        if k == "for":
            i, n, body = s[1:]
            self.n += 2
            me = self.n - 1
            self.loops.append((i, me))
            nxt = f"loop{i} ({i} + 1)"
            c = self.r.randrange(3)
            ls = self.block(body, ("loop", i, nxt)) if c == 0 else None
            if ls is None or me + 1 in self.esc:
                ls = self.block(body)
                if me + 1 in self.esc:
                    ls = [f"escape {me + 1} ({do(ls)}) (return ())"]
                ls += [nxt] if c < 2 else []
            self.loops.pop()
            if c < 2:
                t = f"let {{ loop{i} :: Int -> IO (); loop{i} {i} = if {i} < {n} then {do(['tick'] + ls)} else return () }} in loop{i} 0"
            else:
                t = f"{self.r.choice(['forM_ [0 .. %d] ' % (n - 1), 'flip mapM_ [0 .. %d] ' % (n - 1)])}(\\({i} :: Int) -> {do(['tick'] + ls)})"
            return [f"escape {me} ({t}) (return ())" if me in self.esc else t]
        if k == "try":
            b, kind, x, h = s[1:]
            b, h = do(self.block(b)), do(self.block(h))
            if kind == "any":
                return [f"catchAny ({b}) ({h})"]
            p = f"({kind} {x})"
            if self.p(0.5):
                return [f"catch ({b}) (\\{p} -> {h})"]
            t = self.tmp()
            return [f"{t} <- try ({b})", f"case {t} of {{ Right () -> return (); Left {p} -> {h} }}"]
        if k == "finally":
            b, f = do(self.block(s[1])), do(self.block(s[2]))
            return [f"finally ({b}) ({f})"] if self.p(0.7) else [f"bracket_ (return ()) ({f}) ({b})"]
        if k == "guard":
            return [f"catch ({do(self.block(s[1]))}) (\\e -> out {self.seed} (\"caught \" ++ name e))"]
        if k == "set":
            b, e = self.sub(s[3])
            v = self.nm(s[1])
            return b + [f"writeIORef {v} {'$! ' if self.p(0.4) and s[2] not in 'C' else ''}{e}"]
        if k == "aset":
            b, a = self.args(s[1:])
            return b + [f"wr {' '.join(a)}"]
        if k == "print":
            b, e = self.sub(s[1])
            t = s[1][1]
            if t == "A":
                b, e = self.act(b, f"readIORef {e}")
                return b + [f"out {self.seed} (showL (elems {e}))"]
            return b + [f"out {self.seed} (show{t + chr(39) if t == 'S' else t} {e})"]
        if k == "tick":
            return ["tick"]
        return self.raw(s[1])

    def raw(self, parts):
        """text, its holes pure expressions whose bindings go before it; a block in place"""
        b, out = [], ""
        for x in parts:
            if isinstance(x, str):
                out += x
            elif x[0] == "e":
                c, e = self.sub(x[1])
                b += c
                out += e
            elif x[0] == "m":  # an expression with variables of the text's own: an action
                out += "(" + do(self.tail(x[1])) + ")"
            else:
                out += "(" + do(self.block(x[1])) + ")"
        return b + [x.strip() for x in out.split("\n")]

    # -- expressions
    def sub(self, e):
        """(bindings, pure text) of e"""
        k, a = e[0], e[2:]
        f = getattr(self, "e_" + k, None)
        if f:
            return f(e)
        b, a = self.args(a)
        if k in BIN:
            return b, f"({a[0]} {BIN[k]} {a[1]})"
        if k in FN:
            return b, f"({FN[k]} {' '.join(a)})"
        if k in ("quo", "rem"):
            return b, f"({a[0]} `{self.r.choice(['quot', 'div'] if k == 'quo' else ['rem', 'mod'])}` {a[1]})"
        raise ValueError(k)

    def args(self, es):
        b, out = [], []
        for e in es:
            c, x = self.sub(e)
            b += c
            out.append(x)
        return b, out

    def act(self, b, t):
        v = self.tmp()
        return b + [f"{v} <- {t}"], v

    def e_int(self, e):
        return [], f"({e[2]} :: Int)"

    def e_flt(self, e):
        return [], {"nan": "(0 / 0 :: Double)", "inf": "(1 / 0 :: Double)", "-inf": "(-1 / 0 :: Double)"}.get(e[2], f"({e[2]} :: Double)")

    def e_bool(self, e):
        return [], str(e[2])

    def e_str(self, e):
        return [], '"' + e[2].replace("\\", "\\\\").replace('"', '\\"').replace("\t", "\\t").replace("\n", "\\n") + '"'

    def e_var(self, e):
        v = self.nm(e[2])
        return self.act([], f"readIORef {v}") if e[2] in self.mut else ([], v)

    def e_list(self, e):
        b, a = self.args(e[2])
        return b, "[" + ", ".join(a) + "]"

    def e_arr(self, e):
        b, a = self.args(e[2])
        return self.act(b, "mkA [" + ", ".join(a) + "]")

    def e_mkarr(self, e):
        b, x = self.sub(e[3])
        return self.act(b, f"mkA (replicate {e[2]} {x})")

    def e_aget(self, e):
        b, a = self.args(e[2:])
        return self.act(b, "rd " + " ".join(a))

    def e_len(self, e):
        b, x = self.sub(e[2])
        return self.act(b, f"lenA {x}") if e[2][1] == "A" else (b, f"(length {x})")

    def e_ix(self, e):
        b, a = self.args(e[2:])
        b, n = self.act(b, f"lenA {a[1]}")
        return b, f"({a[0]} `mod` {n})"

    def e_shl(self, e):
        b, x = self.sub(e[2])
        return b, f"({x} `shiftL` {e[3]})"

    def e_shr(self, e):
        b, x = self.sub(e[2])
        return b, f"({x} `{self.r.choice(['shiftR', 'unsafeShiftR'])}` {e[3]})"

    def e_cut(self, e):
        b, x = self.sub(e[2])
        return b, f"(cut{e[1]} {x})"

    def e_call(self, e):
        b, a = self.args(e[3])
        return self.act(b, " ".join([self.nm(e[2])] + a))

    def e_callc(self, e):
        b, a = self.args(e[2:])
        return self.act(b, " ".join(a))

    def e_lam(self, e):
        return [], f"(\\({e[2]} :: Int) -> {do(self.tail(e[3]))})"

    def e_ifx(self, e):
        b, c = self.sub(e[2])
        (bx, x), (by, y) = self.sub(e[3]), self.sub(e[4])
        if bx or by:
            return self.act(b, f"if {c} then {do(bx + ['return ' + x])} else {do(by + ['return ' + y])}")
        return b, f"(if {c} then {x} else {y})"

    def shortcut(self, e, op, stop):
        b, x = self.sub(e[2])
        by, y = self.sub(e[3])
        if by:
            return self.act(b, f"if {x} then {do(by + ['return ' + y]) if stop == 'False' else 'return True'} else {'return False' if stop == 'False' else do(by + ['return ' + y])}")
        return b, f"({x} {op} {y})"

    def e_and2(self, e):
        return self.shortcut(e, "&&", "False")

    def e_or2(self, e):
        return self.shortcut(e, "||", "True")

    def e_fold(self, e):
        _, _, x, a, f, i, l = e
        b, (i, l) = self.args([i, l])
        bf, f = self.sub(f)
        if bf:
            return self.act(b, f"foldM (\\({a} :: Int) ({x} :: Int) -> {do(bf + ['return ' + f])}) {i} {l}")
        return b, f"({self.r.choice(['foldl', 'foldl' + chr(39)])} (\\({a} :: Int) ({x} :: Int) -> {f}) {i} {l})"

    def e_map(self, e):
        b, l = self.sub(e[4])
        bf, f = self.sub(e[3])
        if bf:
            return self.act(b, f"mapM (\\({e[2]} :: Int) -> {do(bf + ['return ' + f])}) {l}")
        return b, f"(map (\\({e[2]} :: Int) -> {f}) {l})" if self.p(0.5) else f"[{f} | {e[2]} <- {l}]"

    def e_filter(self, e):
        b, l = self.sub(e[4])
        bf, f = self.sub(e[3])
        if bf:
            return self.act(b, f"filterM (\\({e[2]} :: Int) -> {do(bf + ['return ' + f])}) {l}")
        return b, f"(filter (\\({e[2]} :: Int) -> {f}) {l})"

    def e_match(self, e):
        _, _, v, a, x, b, c, y, l, r, z = e
        bs, v = self.sub(v)
        xs = [self.sub(q) for q in (x, y, z)]
        ps = [f"VA {a}", f"VB {b} {c}", f"VN {l} {r}"]
        if any(q for q, _ in xs):
            return self.act(bs, f"case {v} of {{ " + "; ".join(f"{p} -> {do(q + ['return ' + t])}" for p, (q, t) in zip(ps, xs)) + " }")
        return bs, f"(case {v} of {{ " + "; ".join(f"{p} -> {t}" for p, (_, t) in zip(ps, xs)) + " })"


# -- what only Haskell has
def hole(g, t="I", d=2):
    return ("e", g.under([], lambda: g.expr(t, d)))


def act(g, vs, t="I", d=2):
    return ("m", g.under([(v, "I", False) for v in vs], lambda: g.expr(t, d)))


def pure(g, vs, t="I", d=2):
    """an expression that reads no variable of the program's, so that it binds nothing"""
    keep = g.env, g.fns, g.nocall
    g.env, g.fns, g.nocall = [(v, "I", False) for v in vs], [], 1
    while True:
        e = g.expr(t, d)
        if not any(x and x[0] in ("callc", "aget", "mkarr", "arr", "call", "ix") or x[:2] == ("len", "I") and x[2][1] == "A" for x in walk(e)):
            break
    g.env, g.fns, g.nocall = keep
    return ("e", e)


def body(g, vs=(), d=1, n=1):
    keep = g.loops, g.ret
    g.loops, g.ret = 0, None
    b = g.under([(v, "I", False) for v in vs], lambda: g.block(d, n))
    g.loops, g.ret = keep
    return ("b", b)


def x_lazy(g):
    a, b = g.new("a"), g.new("b")
    o = f"\nout {g.seed} "
    return raw(f"let {{ {a} :: Int; {a} = ", hole(g), f"; {b} :: [Int]; {b} = [{a}, undefined, throw (E1 {a}), ", hole(g), " `div` 0] }", f"{o}(show (length {b}))", f"{o}(show (take 1 {b}))",
               f"{o}(show (take 6 (iterate (\\{a} -> ", pure(g, [a]), f") {a})))", f"{o}(show (fst ({a}, error \"never\" :: Int)))", f"{o}(let {{ fibs = 0 : 1 : zipWith (+) fibs (drop 1 fibs) }} in show (fibs !! 90 :: Int))",
               f"{o}(show (or (map (> {a}) ({a} + 1 : {b}))))", f"{o}(show ({b} !! ", str(g.r.randint(0, 3)), "))")


def x_sharing(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"{a} <- newIORef (0 :: Int)\nlet {{ f :: Int -> Int; f x | x > 100 = y | y == 3, even x = y + y | otherwise = y * x + z where {{ y = unsafePerformIO (do {{ modifyIORef {a} (+ 1); return (x + ", pure(g, []), ") }); z = y - x } }",
               f"\nout {g.seed} (show (f ", hole(g), f"))\nlet {{ {b} = f 2 }}\nout {g.seed} (show [{b}, {b}, {b}])\nn <- readIORef {a}\nout {g.seed} (show n)\nlet {{ e = throw (E1 5) :: Int }}\nr <- try (evaluate e)\nq <- try (evaluate (e + 1))\n"
               f"out {g.seed} (either (\\(E1 n) -> show n) show r ++ either (\\(E1 n) -> show n) show q)")


def x_seq(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"let {{ {a} :: Int; {a} = ", hole(g), f"; {b} :: Int; {b} = ", hole(g), f" }}\nout {g.seed} (show (({a} `seq` 1, {b}) `seq` (2 :: Int)))\nout {g.seed} (show ({a} `quot` {b} `seq` {b}))\n"
               f"let {{ g :: Int -> Int -> Int; g !x y = if x > 3 then x else y; h :: Int -> Int -> Int; h n !acc = if n <= 0 then acc else h (n - 1) (acc + n * ", pure(g, []), f") }}\nout {g.seed} (show (g 5 undefined))\nout {g.seed} (show (h 50 {a}))\nout {g.seed} (show ((undefined :: Int -> Int) `seq` ()))")


def x_classes(g):
    a = g.new("a")
    return raw(f"let {{ {a} :: Int; {a} = ", hole(g), f" }}\nout {g.seed} (show [area (Sq {a}), twice (Sq {a}), area Un, twice Un, area [Sq 1, Sq {a}], twice [[Un], []], area (Sq 2, [Un, Un])])\nout {g.seed} (show (sum [ twice s | Any s <- [Any (Sq {a}), Any Un, Any [(Un, Sq 3)]] ]))\n"
               f"out {g.seed} (show (Rec {{ rx = negate {a}, ry = Just (-1.5) }}, {a} :+: 3 :+: Nil (-2), [minBound .. maxBound :: Un]))\nout {g.seed} (show (compare (Rec {a} Nothing) (Rec {a} (Just 0)), (1 :+: Nil {a}) < (1 :+: Nil 4), Left {a} == (Right True :: Either Int Bool)))\n"
               f"let {{ depth :: forall b. Show b => Int -> b -> String; depth n x = if n <= 0 then show x else depth (n - 1) (x, n) }}\nout {g.seed} (depth 3 {a})")


def x_state(g):
    a = g.new("a")
    return raw("let { get' = St (\\s -> (s, s)); put' s = St (\\_ -> ((), s)); step :: Int -> St Int Int; step ", a, " = do { s <- get'; when (s > ", pure(g, []), f") (put' (s - {a})); put' (s + ", pure(g, [a]), f"); t <- get'; return (t * {a}) }} }}\nout {g.seed} (show (runSt (mapM step ", hole(g, "L"), ") ", hole(g), f"))\n"
               f"out {g.seed} (show (runST (do {{ r <- newSTRef (0 :: Int); forM_ [1 .. 5] (\\{a} -> modifySTRef r (+ ", pure(g, [a]), ")); readSTRef r })))")


def x_integer(g):
    a, b = g.new("a"), g.new("b")
    o = f"\nout {g.seed} (show "
    return raw(f"let {{ {a}, {b} :: Integer; {a} = fromIntegral ", hole(g), f" * 2 ^ (65 :: Int) + 1; {b} = fromIntegral ", hole(g), f" }}{o}[{a} * {b}, {a} - {b}, {a} * {a}, negate {a} `shiftR` 3, {a} .&. {b}, xor {a} (negate {b}), gcd {a} {b}, abs {b}, signum {a}]){o}(fromInteger {a} :: Int, fromInteger {b} :: Word8, fromInteger {a} :: Double, compare {a} {b}))"
               f"{o}({a} `divMod` {b})){o}({a} `quotRem` (negate 7))){o}(fromIntegral {b} :: Int8, fromIntegral {b} :: Word, fromIntegral {b} * 3 :: Int32, popCount (fromIntegral {b} :: Int), testBit {b} 5, (fromIntegral {b} :: Word16) `rotateL` 3)){o}(minBound `div` (-1 :: Int)))")


def x_lists(g):
    a, b = g.new("a"), g.new("b")
    o = f"\nout {g.seed} (show "
    return raw(f"let {{ {a}, {b} :: [Int]; {a} = ", hole(g, "L"), f"; {b} = ", hole(g, "L"), f" }}{o}(sort {a}, nub ({a} ++ {b}), zip {a} (cycle [1 :: Int, 2]), span (< 5) {a}, partition even {b}, group {b})){o}(foldr (\\x r -> if x > 100 then [x] else x : r) [] ({a} ++ [101, undefined]))){o}(sortBy (\\x y -> compare y x) {a}, isPrefixOf {a} {b}, lookup 3 (zip {a} {b}), {a} \\\\ {b}))"
               f"{o}(Map.toList (Map.fromListWith (+) [(x `mod` 3, x) | x <- {a} ++ {b}]))){o}(words \"a  b c\", unwords [\"x\", \"y\"], lines \"p\\nq\\n\", map toUpper \"abz\", ord 'a')){o}(maximum {a})){o}(scanl (-) 1 {b}, intercalate [0] [{a}, {b}], transpose [{a}, {b}])){o}(read (show {a}) == {a}))")


def x_doubles(g):
    a, b = g.new("a"), g.new("b")
    o = f"\nout {g.seed} (show "
    return raw(f"let {{ {a}, {b} :: Double; {a} = ", hole(g, "F"), f"; {b} = ", hole(g, "F"), f" }}{o}(isNaN {a}, {a} == {a}, {a} < {b}, compare {a} {b}, isNegativeZero {b}, isInfinite {a})){o}(max {a} {b} == {a}, signum {b} == {b}, floatDigits {a}, properFraction 2.75 :: (Int, Double)))"
               f"{o}(round (2.5 :: Double) :: Int, round (-3.5 :: Double) :: Int, ceiling (0.1 :: Double) :: Int, floor (-0.5 :: Double) :: Int, truncate (1e10 :: Double) :: Int)){o}(if isNaN {a} || isInfinite {a} then (0, 0) else decodeFloat {a})){o}(if isNaN {b} then 0 else {b})){o}(realToFrac {b} * (0 :: Float) == 0, fromIntegral (3 :: Int) / 2 :: Float))")


def x_exceptions(g):
    a, b = g.new("a"), g.new("b")
    return raw("r <- try (", body(g), f") :: IO (Either ArithException ())\nout {g.seed} (show r)\n{a} <- bracket (do {{ out {g.seed} \"acquire\"; return 5 }}) (\\n -> out {g.seed} (\"release \" ++ show n)) (\\{a} -> ", act(g, [a]), f") `catch` (\\(E1 {b}) -> ", act(g, [b]),
               f")\nout {g.seed} (showI {a})\n(evaluate (length [", hole(g), f", {a} `div` 0]) >>= \\n -> out {g.seed} (show n)) `onException` out {g.seed} \"not here\"\n"
               f"((throwIO (E1 1) `finally` throwIO (E2 \"f\")) `catch` \\(E2 s) -> out {g.seed} s) `catch` \\(E1 n) -> out {g.seed} (show n)\n_ <- evaluate (if {a} > 0 then {a} else error \"neg\")\nmask (\\restore -> restore (", body(g), f") `onException` out {g.seed} \"masked\")")


def x_mutual(g):
    a, b, n = g.new("a"), g.new("b"), g.new("n")
    return raw(f"let {{ ev, od :: Int -> Int -> Int; ev {n} {a} | {n} <= 0 = {a} | ", pure(g, [n, a], "B"), f" = od ({n} - 1) ", pure(g, [n, a]), f" | otherwise = od ({n} - 2) ({a} + 1); od {n} {b} = case {n} of {{ 0 -> {b}; 1 -> ", pure(g, [b]), f"; _ | {n} < 0 -> -1 | otherwise -> ev ({n} - 1) ", pure(g, [n, b]), " } }",
               f"\nout {g.seed} (show (ev {g.r.choice([3, 10, 501])} ", hole(g), f"))\nlet {{ comp = foldr (.) id [(+ 1), \\{a} -> ", pure(g, [a]), f", subtract 3] }}\nout {g.seed} (show (map comp ", hole(g, "L"), "))")


EXTRAS = [x_lazy, x_sharing, x_seq, x_classes, x_state, x_integer, x_lists, x_doubles, x_exceptions, x_mutual]
