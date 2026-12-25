import System.IO
main :: IO ()
main = do
  putStr "name? " >> hFlush stdout
  n <- getLine
  hSetBuffering stdout LineBuffering
  putStrLn ("hello " ++ n)
  m <- getLine
  putStrLn ("bye " ++ m)
