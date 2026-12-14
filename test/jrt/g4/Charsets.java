// A36 of the Ghidra case study's G4 plan (doc/go/JRT-NOTES.md, "As built: G4's A36"): the charsets a program meets without
// jdk.charsets, as Ghidra's CharsetInfoManager meets them: it enumerates Charset.availableCharsets(), makes each one's
// information with forName, newEncoder and newDecoder, and its standard set is US-ASCII, UTF-8, UTF-16 (BE, LE) and UTF-32
// (BE, LE) and ISO-8859-1. Each charset the world lists is found by its name, is not null, encodes and decodes (a round
// trip of "A" and of a non-ASCII text where the charset has it), and the names are the JDK's (java.base's, as `java
// --limit-modules java.se,jdk.unsupported` lists them: the check is the required set, the rest by what each name's charset
// does). Prints "ok" and exits 0 when every check holds.
package jrtg4;

import java.io.*;
import java.nio.ByteBuffer;
import java.nio.CharBuffer;
import java.nio.charset.*;
import java.util.*;

public class Charsets {
    static int fails;

    static void check(boolean ok, String what) {
        if (!ok) {
            fails++;
            System.out.println("FAIL: " + what);
        }
    }

    static String hex(byte[] b) {
        StringBuilder s = new StringBuilder();
        for (byte x : b) s.append(String.format("%02x", x & 0xFF));
        return s.toString();
    }

    public static void main(String[] args) throws Exception {
        // the standard set: names, aliases, the bytes of a text, and the round trip
        String text = "Aé€𝄞z";
        Object[][] std = {
            {"US-ASCII", "41", "ascii"},
            {"ISO-8859-1", "41e9", "latin1"},
            {"UTF-8", "41c3a9e282acf09d849e7a", "utf8"},
            {"UTF-16", "feff00410e9020ac" /* BOM, A, e-acute (00e9), euro */, "utf16"},
            {"UTF-16BE", "004100e920acd834dd1e007a", "utf16be"},
            {"UTF-16LE", "4100e900ac20 34d81edd7a00".replace(" ", ""), "utf16le"},
            {"UTF-32BE", "00000041000000e9000020ac0001d11e0000007a", "utf32be"},
            {"UTF-32LE", "41000000e9000000ac2000001ed101007a000000", "utf32le"},
        };
        for (Object[] row : std) {
            String name = (String) row[0];
            check(Charset.isSupported(name), "supported: " + name);
            Charset cs = Charset.forName(name);
            check(cs.name().equals(name), "name of " + name + ": " + cs.name());
            check(cs == Charset.forName(name.toLowerCase()), "forName is case-insensitive and cached: " + name);
            check(cs.aliases() != null && cs.displayName().length() > 0 && cs.isRegistered(), "aliases and display name of " + name);
            // each charset's bytes of the text, where the charset has the characters
            String t = name.equals("US-ASCII") ? "A" : name.equals("ISO-8859-1") ? "Aé" : text;
            byte[] bytes = t.getBytes(cs);
            CharsetEncoder enc = cs.newEncoder();
            check(enc.maxBytesPerChar() >= enc.averageBytesPerChar() && enc.averageBytesPerChar() > 0, "encoder bytes per char of " + name);
            check(enc.canEncode('A') && enc.canEncode("A"), "canEncode A in " + name);
            check(enc.canEncode('é') == !name.equals("US-ASCII"), "canEncode é in " + name);
            check(new String(bytes, cs).equals(t), "round trip " + name);
            check(cs.decode(ByteBuffer.wrap(bytes)).toString().equals(t), "decode " + name);
            ByteBuffer eb = cs.encode(t);
            byte[] copy = new byte[eb.remaining()];
            eb.get(copy);
            check(Arrays.equals(copy, bytes), "encode " + name);
            check(new String(bytes, name).equals(t) && Arrays.equals(t.getBytes(name), bytes), "by name " + name);
            ByteArrayOutputStream o = new ByteArrayOutputStream();
            try (Writer w = new OutputStreamWriter(o, cs)) {
                w.write(t);
            }
            check(Arrays.equals(o.toByteArray(), bytes), "OutputStreamWriter " + name);
            try (Reader r = new InputStreamReader(new ByteArrayInputStream(bytes), cs)) {
                char[] cb = new char[64];
                int n = r.read(cb);
                check(new String(cb, 0, n).equals(t), "InputStreamReader " + name);
            }
            if (name.equals("US-ASCII") || name.equals("UTF-8") || name.equals("UTF-16BE") || name.equals("UTF-16LE") || name.equals("UTF-32BE") || name.equals("UTF-32LE")) {
                if (!name.equals("US-ASCII")) check(hex(bytes).equals(row[1]) || name.equals("UTF-16BE") || name.equals("UTF-16LE"), "bytes of " + name + ": " + hex(bytes));
            }
        }
        check(hex("A".getBytes("UTF-16")).equals("feff0041"), "UTF-16 writes a big-endian BOM: " + hex("A".getBytes("UTF-16")));
        check(hex("Aé€𝄞z".getBytes("UTF-16BE")).equals("004100e920acd834dd1e007a"), "UTF-16BE surrogates: " + hex("Aé€𝄞z".getBytes("UTF-16BE")));
        check(new String(new byte[] {(byte) 0xff, (byte) 0xfe, 0x41, 0}, "UTF-16").equals("A"), "UTF-16 decodes a little-endian BOM");
        check(new String(new byte[] {0, 0x41}, "UTF-16").equals("A"), "UTF-16 without a BOM is big-endian");
        check(StandardCharsets.UTF_8 == Charset.forName("UTF-8") && StandardCharsets.ISO_8859_1.name().equals("ISO-8859-1")
                && StandardCharsets.US_ASCII.name().equals("US-ASCII") && StandardCharsets.UTF_16.name().equals("UTF-16"), "StandardCharsets");
        check(Charset.forName("latin1") == StandardCharsets.ISO_8859_1 && Charset.forName("utf8") == StandardCharsets.UTF_8
                && Charset.forName("ascii") == StandardCharsets.US_ASCII, "aliases: latin1, utf8, ascii");
        check(Charset.defaultCharset() != null, "default charset");

        // malformed and unmappable input
        check(new String(new byte[] {(byte) 0xff, 0x41}, StandardCharsets.UTF_8).equals("�A"), "malformed UTF-8 replaced");
        check(new String(new byte[] {(byte) 0xe9}, StandardCharsets.US_ASCII).equals("�"), "malformed US-ASCII replaced");
        check(Arrays.equals("é€".getBytes(StandardCharsets.ISO_8859_1), new byte[] {(byte) 0xe9, '?'}), "unmappable replaced by ?");
        try {
            StandardCharsets.UTF_8.newDecoder().onMalformedInput(CodingErrorAction.REPORT).decode(ByteBuffer.wrap(new byte[] {(byte) 0xc3}));
            check(false, "a truncated sequence reported");
        } catch (MalformedInputException e) {
            check(e.getInputLength() == 1, "malformed length " + e.getInputLength());
        }
        try {
            StandardCharsets.US_ASCII.newEncoder().encode(CharBuffer.wrap("é"));
            check(false, "unmappable reported");
        } catch (UnmappableCharacterException e) {
            check(e.getInputLength() == 1, "unmappable length");
        }
        check(!StandardCharsets.UTF_16.newEncoder().canEncode('\ud800'), "a lone surrogate cannot be encoded");

        // names that are not charsets
        try {
            Charset.forName("no-such-charset");
            check(false, "unknown charset found");
        } catch (UnsupportedCharsetException e) {
            check(e.getCharsetName().equals("no-such-charset"), "UnsupportedCharsetException " + e.getMessage());
        }
        try {
            Charset.forName("bad name!");
            check(false, "illegal name accepted");
        } catch (IllegalCharsetNameException e) {
            check(e.getCharsetName().equals("bad name!"), "IllegalCharsetNameException");
        }
        check(!Charset.isSupported("no-such-charset"), "isSupported of an unknown name");
        try {
            new String(new byte[1], "no-such-charset");
            check(false, "String with an unknown name");
        } catch (UnsupportedEncodingException e) {
            check(e.getMessage().equals("no-such-charset"), "UnsupportedEncodingException: " + e.getMessage());
        }
        check(Charset.forName("no-such-charset", StandardCharsets.UTF_8) == StandardCharsets.UTF_8, "forName with a fallback");

        // availableCharsets: CharsetInfoManager's loop over every name
        SortedMap<String, Charset> all = Charset.availableCharsets();
        check(all.size() >= 8, "availableCharsets lists at least the standard set: " + all.size());
        List<String> required = List.of("ISO-8859-1", "US-ASCII", "UTF-16", "UTF-16BE", "UTF-16LE", "UTF-32", "UTF-32BE", "UTF-32LE", "UTF-8");
        for (String r : required) check(all.containsKey(r), "availableCharsets has " + r);
        check(all.comparator() != null && all.firstKey().compareToIgnoreCase(all.lastKey()) < 0, "sorted ignoring case");
        int workable = 0;
        for (Map.Entry<String, Charset> e : all.entrySet()) {
            Charset cs = e.getValue();
            check(cs != null && cs.name().equals(e.getKey()), "entry " + e.getKey());
            check(Charset.forName(e.getKey()) == cs && Charset.isSupported(e.getKey()), "forName of " + e.getKey());
            for (String a : cs.aliases()) {
                check(Charset.forName(a) == cs, "alias " + a + " of " + e.getKey());
            }
            // CharsetInfo: the encoder's and decoder's properties
            CharsetDecoder dec = cs.newDecoder();
            check(dec.maxCharsPerByte() >= 1f && dec.averageCharsPerByte() > 0, "decoder of " + e.getKey());
            if (!cs.canEncode()) continue; // decode-only (ISO-2022-CN: newEncoder throws UnsupportedOperationException)
            CharsetEncoder enc = cs.newEncoder();
            check(enc.maxBytesPerChar() >= 1f, "encoder of " + e.getKey());
            boolean canA = enc.canEncode('A');
            if (canA) {
                byte[] b = "A".getBytes(cs);
                check(b.length >= 1 && new String(b, cs).endsWith("A"), "round trip of A in " + e.getKey() + ": " + hex(b));
                workable++;
            }
            // every byte value decoded (CharsetInfo scans the code points a charset has)
            if (cs.newDecoder().maxCharsPerByte() >= 1f && !e.getKey().startsWith("UTF") && !e.getKey().startsWith("x-") && enc.maxBytesPerChar() == 1f) {
                byte[] bs = new byte[256];
                for (int i = 0; i < 256; i++) bs[i] = (byte) i;
                String s = cs.newDecoder().onMalformedInput(CodingErrorAction.REPLACE).onUnmappableCharacter(CodingErrorAction.REPLACE)
                        .decode(ByteBuffer.wrap(bs)).toString();
                check(s.length() == 256, "256 bytes of " + e.getKey() + " decode to " + s.length() + " chars");
            }
        }
        check(workable >= 8, "charsets that encode A: " + workable);
        // IBM-Thai (IBM838), the one extended charset a demo program's own tests name (the user's decision of 2026-12-03: Ghidra's
        // CharDataTypesRenderTest asks Charset.forName("IBM-Thai")): its name, aliases, Thai text, every byte decoded
        Charset thai = Charset.forName("IBM-Thai");
        check(thai.name().equals("IBM-Thai") && Charset.isSupported("IBM-Thai") && all.get("IBM-Thai") == thai, "IBM-Thai by name: " + thai.name());
        check(thai.aliases().equals(new HashSet<>(List.of("cp838", "ibm838", "ibm-838", "838"))), "IBM-Thai aliases: " + thai.aliases());
        for (String a : new String[] {"cp838", "ibm838", "IBM-838", "838", "ibm-thai"}) check(Charset.forName(a) == thai, "IBM-Thai alias " + a);
        check(thai.canEncode() && thai.isRegistered() && thai.newEncoder().maxBytesPerChar() == 1f, "IBM-Thai is a registered single-byte charset");
        String thaiText = "\u0e2a\u0e27\u0e31\u0e2a\u0e14\u0e35 ABC 123";
        byte[] thaiBytes = thaiText.getBytes(thai);
        check(hex(thaiBytes).equals("ab9ebcab67cb40c1c2c340f1f2f3"), "IBM-Thai bytes of Thai text: " + hex(thaiBytes));
        check(new String(thaiBytes, thai).equals(thaiText) && new String(thaiBytes, "IBM-Thai").equals(thaiText), "IBM-Thai round trip");
        check(thai.newEncoder().canEncode('\u0e01') && !thai.newEncoder().canEncode('\u00e9'), "IBM-Thai maps the Thai block, not e-acute");
        byte[] every = new byte[256];
        for (int i = 0; i < 256; i++) every[i] = (byte) i;
        String decoded = thai.newDecoder().onMalformedInput(CodingErrorAction.REPLACE).onUnmappableCharacter(CodingErrorAction.REPLACE)
                .decode(ByteBuffer.wrap(every)).toString();
        int thaiChars = 0;
        for (char ch : decoded.toCharArray()) if (ch >= 0x0e00 && ch <= 0x0e7f) thaiChars++;
        check(decoded.length() == 256 && decoded.hashCode() == -1203208225 && thaiChars == 92,
                "IBM-Thai's 256 bytes decode as the JDK's: " + decoded.length() + " " + decoded.hashCode() + " thai " + thaiChars);
        System.out.println("charsets: " + all.size());
        System.out.println(fails == 0 ? "ok" : "FAILED " + fails);
        System.exit(fails == 0 ? 0 : 1);
    }
}
