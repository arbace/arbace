import System.Exit
import System.IO
main :: IO ()
main = do
  hSetBuffering stdout LineBuffering
  putStrLn "line 1" >> hPutStrLn stderr "err 1"
  putStr "flushed " >> hFlush stdout >> hPutStrLn stderr "err 2"
  hSetBuffering stdout NoBuffering
  putStr "at once " >> hPutStrLn stderr "err 3"
  hSetBuffering stdout (BlockBuffering Nothing)
  putStrLn "kept" >> hPutStrLn stderr "err 4"
  hFlush stdout
  putStrLn "last" >> hPutStrLn stderr "err 5"
  exitWith (ExitFailure 3)
