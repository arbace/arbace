/*
 * @test
 * @summary JB2: java.time.chrono's registry: Chronology.of by id and calendar type, ofLocale (the "ca"
 *          extension, ja_JP_JP), getAvailableChronologies, ChronoLocalDate.from and Chronology.from,
 *          dates of each chronology from a temporal of another, and the unknown chronology's error
 */
import java.time.DateTimeException;
import java.time.LocalDate;
import java.time.chrono.ChronoLocalDate;
import java.time.chrono.Chronology;
import java.time.chrono.HijrahDate;
import java.time.chrono.JapaneseDate;
import java.time.chrono.MinguoDate;
import java.time.chrono.ThaiBuddhistDate;
import java.util.Locale;
import java.util.TreeSet;

public class ChronoLookup {
    static void p(Object o) { System.out.println(o); }

    public static void main(String[] args) {
        TreeSet<String> ids = new TreeSet<>();
        for (Chronology c : Chronology.getAvailableChronologies()) {
            ids.add(c.getId() + "/" + c.getCalendarType());
        }
        p(ids);
        String[] names = {"ISO", "iso8601", "Japanese", "japanese", "Minguo", "roc", "ThaiBuddhist", "buddhist",
                          "Hijrah-umalqura", "islamic-umalqura"};
        for (String n : names) {
            Chronology c = Chronology.of(n);
            p(n + " -> " + c.getId() + " " + c.getClass().getSimpleName());
        }
        for (String n : new String[] {"Hijrah", "islamic", "gregory", "Coptic", "japanese "}) {
            try { p(n + " -> " + Chronology.of(n)); }
            catch (DateTimeException e) { p(n + " -> " + e.getMessage()); }
        }
        Locale[] locs = {Locale.of("ja", "JP", "JP"), Locale.of("th", "TH", "TH"), Locale.of("th", "TH"), Locale.of("ar", "SA"), Locale.TAIWAN,
                         Locale.forLanguageTag("en-US-u-ca-japanese"), Locale.forLanguageTag("zh-TW-u-ca-roc"),
                         Locale.forLanguageTag("th-TH-u-ca-buddhist"), Locale.forLanguageTag("ar-SA-u-ca-islamic-umalqura"),
                         Locale.forLanguageTag("en-u-ca-iso8601"), Locale.forLanguageTag("en-u-ca-gregory")};
        for (Locale l : locs) {
            try { p(l + " [" + l.toLanguageTag() + "] -> " + Chronology.ofLocale(l).getId()); }
            catch (DateTimeException e) { p(l + " -> " + e.getMessage()); }
        }
        try { p(Chronology.ofLocale(Locale.forLanguageTag("en-u-ca-coptic"))); }
        catch (DateTimeException e) { p("coptic -> " + e.getMessage()); }
        LocalDate iso = LocalDate.of(2026, 12, 7);
        ChronoLocalDate[] ds = {JapaneseDate.from(iso), HijrahDate.from(iso), MinguoDate.from(iso), ThaiBuddhistDate.from(iso)};
        for (ChronoLocalDate d : ds) {
            ChronoLocalDate back = ChronoLocalDate.from(d);
            p(d + " " + Chronology.from(d).getId() + " " + back.equals(d) + " " + LocalDate.from(d) + " "
              + JapaneseDate.from(d) + " " + HijrahDate.from(d) + " " + MinguoDate.from(d) + " " + ThaiBuddhistDate.from(d)
              + " " + d.atTime(java.time.LocalTime.NOON) + " " + d.isSupported(java.time.temporal.ChronoField.ERA));
            for (Chronology c : new Chronology[] {Chronology.of("ISO"), Chronology.of("Japanese"), Chronology.of("Minguo"),
                                                 Chronology.of("ThaiBuddhist"), Chronology.of("Hijrah-umalqura")}) {
                p("  " + c.getId() + ": " + c.date(d) + " " + c.dateEpochDay(d.toEpochDay()).compareTo(d) + " "
                  + ChronoLocalDate.timeLineOrder().compare(c.date(d), d));
            }
        }
        p(Chronology.from(LocalDate.of(2000, 1, 1)).getId() + " " + Chronology.of("Japanese").compareTo(Chronology.of("Minguo"))
          + " " + Chronology.of("Japanese").equals(Chronology.of("japanese")));
    }
}
