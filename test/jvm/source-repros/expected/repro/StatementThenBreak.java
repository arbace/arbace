package repro;

import java.io.IOException;
import java.io.Reader;

public class StatementThenBreak {
    static void skip(Reader reader) throws IOException {
        while (true) {
            reader.mark(10);
            int c = reader.read();
            if (Character.isWhitespace((char)c)) {
                continue;
            }

            reader.reset();
            break;
        }
    }
}
