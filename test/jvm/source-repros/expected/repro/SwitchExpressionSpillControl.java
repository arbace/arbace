package repro;

public class SwitchExpressionSpillControl {
    static int plain(String[] args) {
        int i;

        i = switch (args.length) {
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
                default -> throw new IllegalStateException(new StringBuilder().append("type ").append(n).toString());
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

        label23:
        while (n < a.length) {
            for (int b;;) {
                if (((b = a[n]) & 4) != 0) {
                    break label23;
                }

                if (b > 0) {
                    break;
                }

                a[n] = b + 1;
            }

            n += f.hashCode();
        }
    }

    static Object open(String cmd, Object proxy) throws Exception {
        try {
            return passive(cmd);
        } catch (IllegalStateException e) {
            String errmsg = e.getMessage();
            if (!errmsg.startsWith("PASV") && !errmsg.startsWith("EPSV")) {
                throw e;
            }
        }

        if (proxy != null && proxy.hashCode() == 3) {
            throw new Exception("Passive mode failed");
        }

        StringBuilder port = new StringBuilder(cmd);

        try {
            String addr = port.toString();
            if (addr.isEmpty()) {
                addr = "none";
            }

            port.append(addr);
        } finally {
            port.setLength(0);
        }

        return port;
    }

    static Object passive(String cmd) {
        throw new IllegalStateException(cmd);
    }

    public static void main(String[] args) {
        System.out.println(plain(args));
    }
}
