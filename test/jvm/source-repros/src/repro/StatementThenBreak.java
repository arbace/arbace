package repro;

import java.io.IOException;
import java.io.Reader;

// the decompiler route's t04302 (patch 0022): a loop's statement then break, written after the loop's back edge by javac and
// ended by the break's goto onto the next instruction: kept inside the loop, not sunk after it
public class StatementThenBreak {
    static void skip(Reader reader) throws IOException {
        while (true) {
            reader.mark(10);
            int c = reader.read();
            if (Character.isWhitespace((char) c)) {
                continue;
            }
            reader.reset();
            break;
        }
    }
}
