package repro;

import java.io.IOException;
import java.io.Reader;

// the control of StatementThenBreak: the statement written after the loop
public class StatementThenBreakControl {
    static void skip(Reader reader) throws IOException {
        while (true) {
            reader.mark(10);
            int c = reader.read();
            if (Character.isWhitespace((char) c)) {
                continue;
            }
            break;
        }
        reader.reset();
    }
}
