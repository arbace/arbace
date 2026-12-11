package repro;

import java.io.IOException;
import java.io.Reader;

public class StatementThenBreakControl {
    static void skip(Reader reader) throws IOException {
        for (int c;;) {
            reader.mark(10);
            c = reader.read();
            if (Character.isWhitespace((char)c)) {
                continue;
            }

            break;
        }

        reader.reset();
    }
}
