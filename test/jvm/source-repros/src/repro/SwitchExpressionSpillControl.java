package repro;

// the control of SwitchExpressionSpill: a switch with a synchronized case and no operand below the selector, so no spill; and
// switch expressions whose other case throws, in a method with a try: the result alone at the join (KeyUtil.hashAlgFromHSS'
// shape) and operands below it reached by the case's goto (ObjectStreamClass.FieldReflector's); and a local assigned in an ||
// condition, which javac's table writes twice under one name, no spill's slot (ArrayPrefixHelpers' compute: its scope goes on,
// the method's body no labeled block)
public class SwitchExpressionSpillControl {
    static int plain(String[] args) {
        int i = switch (args.length) {
            case 0 -> 5;
            default -> {
                synchronized (args) {
                    yield 1;
                }
            }
        };
        return i + 2;
    }

    static Object kind(int n) {
        try {
            return switch (n) {
                case 5, 6, 7 -> "sha256";
                default -> throw new IllegalStateException("type " + n);
            };
        } catch (RuntimeException e) {
            throw new IllegalArgumentException("kind", e);
        }
    }

    static void fill(Object[] vals, int[] offsets, char[] codes) {
        for (int i = 0; i < codes.length; i++) {
            vals[offsets[i]] = switch (codes[i]) {
                case 'L', '[' -> String.valueOf(i);
                default -> throw new InternalError();
            };
        }
    }

    static void outer(Object fo, int[] arr, int n) {
        Object f;
        int[] a;
        if ((f = fo) == null || (a = arr) == null) {
            throw new NullPointerException();
        }

        outer:
        while (n < a.length) {
            for (int b;;) {
                if (((b = a[n]) & 4) != 0) {
                    break outer;
                }

                if (b > 0) {
                    break;
                }

                a[n] = b + 1;
            }

            n += f.hashCode();
        }
    }

    public static void main(String[] args) {
        System.out.println(plain(args));
    }
}
