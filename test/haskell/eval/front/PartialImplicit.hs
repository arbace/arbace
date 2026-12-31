{-# LANGUAGE ImplicitParams, PartialTypeSignatures #-}
-- hsi-partial-sig-1230: a signature `(?x :: T, _) => ...` states ?x: it is the caller's, not a default's; the wildcard adds the rest
module Main (main) where
import GHC.Stack

greet :: (?who :: String, _) => String
greet = "hi " ++ ?who

tag :: (?n :: Int, _) => a -> String
tag x = show x ++ "#" ++ show ?n

here :: (?spot :: CallStack, _) => a -> String
here x = show x ++ show (map fst (getCallStack ?spot))

stacked :: (HasCallStack, _) => a -> String
stacked x = show x ++ show (map (srcLocStartLine . snd) (getCallStack callStack))

outer :: HasCallStack => String
outer = stacked 'a'

inferred :: _ => Int -> Int
inferred x = x + ?y

inner :: (?y :: Int) => Int -> Int
inner x = h 1 + let ?y = 100 in h 2 where
  h :: _ => Int -> Int
  h z = z * ?y + x

main :: IO ()
main = do
  let ?who = "ann" in putStrLn greet
  let ?who = "bob" in putStrLn greet
  let ?n = 7 in putStrLn (tag (Just 'c'))
  let ?n = 8 in putStrLn (tag [True])
  putStrLn (here 'x')
  putStrLn (stacked True)
  putStrLn outer
  let ?y = 5 in print (inferred 1, inner 1)
