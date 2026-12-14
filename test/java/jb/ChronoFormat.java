/*
 * @test
 * @summary JB2: DateTimeFormatter with the non-ISO chronologies in ja_JP_JP, th_TH, ar_SA, zh_TW and
 *          English: localized styles, era names by text style, patterns, parsing back, the locale's
 *          localized patterns and the "ca" extension's chronology (non-ASCII printed as escapes)
 */
import java.time.LocalDate;
import java.time.chrono.ChronoLocalDate;
import java.time.chrono.Chronology;
import java.time.chrono.Era;
import java.time.chrono.HijrahChronology;
import java.time.chrono.IsoChronology;
import java.time.chrono.JapaneseChronology;
import java.time.chrono.MinguoChronology;
import java.time.chrono.ThaiBuddhistChronology;
import java.time.format.DateTimeFormatter;
import java.time.format.DateTimeFormatterBuilder;
import java.time.format.DateTimeParseException;
import java.time.format.FormatStyle;
import java.time.format.TextStyle;
import java.time.temporal.ChronoField;
import java.util.Locale;

public class ChronoFormat {
    // non-ASCII characters printed as backslash, u and four hex digits: the output the same whatever stdout's encoding
    static void p(Object o) {
        String s = String.valueOf(o);
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (ch < 0x80) {
                sb.append(ch);
            } else {
                sb.append(String.format("\\u%04x", (int) ch));
            }
        }
        System.out.println(sb);
    }

    public static void main(String[] args) {
        Locale[] locs = {Locale.of("ja", "JP", "JP"), Locale.of("th", "TH"), Locale.of("ar", "SA"), Locale.TAIWAN, Locale.US};
        Chronology[] chronos = {JapaneseChronology.INSTANCE, ThaiBuddhistChronology.INSTANCE, HijrahChronology.INSTANCE,
                                MinguoChronology.INSTANCE, IsoChronology.INSTANCE};
        LocalDate[] isos = {LocalDate.of(2019, 5, 1), LocalDate.of(1989, 1, 7), LocalDate.of(2026, 12, 7)};
        for (Chronology c : chronos) {
            for (Locale l : locs) {
                StringBuilder sb = new StringBuilder(c.getId() + " " + l + " eras:");
                for (Era e : c.eras()) {
                    sb.append(" ").append(e.getDisplayName(TextStyle.FULL, l)).append("|").append(e.getDisplayName(TextStyle.SHORT, l))
                      .append("|").append(e.getDisplayName(TextStyle.NARROW, l));
                }
                p(sb);
                p("  name " + c.getDisplayName(TextStyle.FULL, l));
                for (FormatStyle fs : FormatStyle.values()) {
                    p("  " + fs + " pattern " + DateTimeFormatterBuilder.getLocalizedDateTimePattern(fs, null, c, l));
                    DateTimeFormatter f = DateTimeFormatter.ofLocalizedDate(fs).withLocale(l).withChronology(c);
                    for (LocalDate iso : isos) {
                        String s;
                        try { s = f.format(iso); }
                        catch (RuntimeException e) { p("    " + iso + " format: " + e.getClass().getSimpleName() + ": " + e.getMessage()); continue; }
                        String back;
                        try { back = String.valueOf(LocalDate.from(f.parse(s))); }
                        catch (DateTimeParseException e) { back = "DateTimeParseException: " + e.getMessage(); }
                        p("    " + iso + " " + s + " -> " + back);
                    }
                }
            }
        }
        DateTimeFormatter jp = DateTimeFormatter.ofPattern("GGGGy年M月d日 (E)", Locale.of("ja", "JP", "JP")).withChronology(JapaneseChronology.INSTANCE);
        for (LocalDate iso : new LocalDate[] {LocalDate.of(2019, 4, 30), LocalDate.of(2019, 5, 1), LocalDate.of(1926, 12, 25), LocalDate.of(1873, 1, 1)}) {
            String s = jp.format(iso);
            p(s + " -> " + LocalDate.from(jp.parse(s)) + " " + ChronoLocalDate.from(jp.parse(s)));
        }
        DateTimeFormatter g = DateTimeFormatter.ofPattern("G yyyy-MM-dd", Locale.US);
        p(g.withChronology(JapaneseChronology.INSTANCE).format(LocalDate.of(2019, 5, 1)) + " | "
          + g.withChronology(MinguoChronology.INSTANCE).format(LocalDate.of(1900, 5, 1)) + " | "
          + g.withChronology(ThaiBuddhistChronology.INSTANCE).format(LocalDate.of(2026, 12, 7)) + " | "
          + g.withChronology(HijrahChronology.INSTANCE).format(LocalDate.of(2026, 12, 7)));
        DateTimeFormatter gp = DateTimeFormatter.ofPattern("GGGG yyyy MMMM d", Locale.US);
        p(gp.withChronology(HijrahChronology.INSTANCE).format(LocalDate.of(2024, 4, 9)) + " | "
          + gp.withChronology(JapaneseChronology.INSTANCE).format(LocalDate.of(2024, 4, 9)));
        p(LocalDate.from(gp.withChronology(HijrahChronology.INSTANCE).parse("Anno Hegirae 1445 Shawwal 1")));
        DateTimeFormatter iso = DateTimeFormatter.ISO_LOCAL_DATE.withChronology(JapaneseChronology.INSTANCE);
        p(iso.parse("2019-05-01").query(java.time.temporal.TemporalQueries.chronology()) + " " + ChronoLocalDate.from(iso.parse("2019-05-01")));
        DateTimeFormatter ca = DateTimeFormatter.ofLocalizedDate(FormatStyle.LONG).withLocale(Locale.forLanguageTag("ja-JP-u-ca-japanese"));
        p(ca.getChronology() + " " + ca.format(LocalDate.of(2026, 12, 7)) + " | " + ca.localizedBy(Locale.forLanguageTag("ja-JP-u-ca-japanese")).getChronology());
        DateTimeFormatter th = DateTimeFormatter.ofLocalizedDate(FormatStyle.FULL).localizedBy(Locale.forLanguageTag("th-TH-u-ca-buddhist"));
        p(th.getChronology() + " " + th.format(LocalDate.of(2026, 12, 7)));
        DateTimeFormatter tw = DateTimeFormatter.ofLocalizedDate(FormatStyle.FULL).localizedBy(Locale.forLanguageTag("zh-TW-u-ca-roc"));
        p(tw.getChronology() + " " + tw.format(LocalDate.of(2026, 12, 7)));
        DateTimeFormatter sa = DateTimeFormatter.ofLocalizedDate(FormatStyle.LONG).withLocale(Locale.forLanguageTag("ar-SA-u-ca-islamic-umalqura"));
        p(sa.getChronology() + " " + sa.format(LocalDate.of(2026, 12, 7)));
        DateTimeFormatter b = new DateTimeFormatterBuilder().appendText(ChronoField.ERA, TextStyle.SHORT).appendLiteral(' ')
            .appendValue(ChronoField.YEAR_OF_ERA).appendLiteral('/').appendValue(ChronoField.MONTH_OF_YEAR).toFormatter(Locale.TAIWAN)
            .withChronology(MinguoChronology.INSTANCE);
        p(b.format(LocalDate.of(2026, 12, 7)) + " " + b.format(LocalDate.of(1900, 1, 1)));
    }
}
