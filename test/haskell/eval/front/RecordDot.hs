{-# LANGUAGE OverloadedRecordDot, DuplicateRecordFields, NoFieldSelectors #-}
data P a = P { name :: String, val :: a, next :: Maybe (P a) } deriving Show
data Q = Q { name :: String, inner :: P Int }
data T = T1 { x :: Int, y :: Bool } | T2 { x :: Int }
total :: P Int -> Int
total p = p.val + maybe 0 total p.next
names q = [q.name, q.inner.name]
  where _ = q.inner :: P Int
longest :: [Q] -> String
longest qs = foldr (\q acc -> if length q.name > length acc then q.name else acc) "" qs
area r = let { w = r.x; h = if r.y then 2 else 1 } in w * h
  where _ = [r, T2 0]
main = do
  let p = P { name = "a", val = 1, next = Just P { name = "bb", val = 2, next = Nothing } }
      q = Q { name = "q", inner = p }
  print (total p, names q, longest [q, Q "longer" p], area (T1 3 True))
  print (map (.name) [p], map (.inner.val) [q, q], fmap (.val) p.next, (.next) p)
  print $ (p { val = "str", next = Nothing }).val
  print (sum (map (.x) [T1 1 False, T2 5]), q.inner.val * 2 + 1)
