{-# LANGUAGE ImpredicativeTypes #-}
xs :: [(forall a. Show a => a -> String, Int)]
xs = [(show, 1), (\x -> show [x], 2)]
ids :: [forall a. a -> a]
ids = [id, \x -> x]
type Sh = forall a. Show a => a -> String
ps :: Maybe Sh
ps = Just show
main = do
  print (map (\(s, n) -> s n ++ s (toEnum 113 :: Char)) xs)
  print (map (\f -> (f 1, f 'c')) ids)
  print (maybe "no" (\(s :: Sh) -> s 'x' ++ s True) ps)
  print (length (reverse ids), (head ids) 'q', zipWith (\f n -> f n) ids [1, 2 :: Int])
  print (foldr (\f acc -> f acc) 'z' ids, fmap (\s -> s [1]) ps)
