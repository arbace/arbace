/*
 * @test
 * @summary JB2: java.time.chrono's Japanese calendar: dates to and from ISO, the eras and their
 *          boundaries (Meiji 6 to Reiwa), fields and ranges, plus/minus/until, periods, and the
 *          errors of dates outside an era or before Meiji 6
 */
import java.time.LocalDate;
import java.time.chrono.ChronoLocalDate;
import java.time.chrono.ChronoPeriod;
import java.time.chrono.Era;
import java.time.chrono.JapaneseChronology;
import java.time.chrono.JapaneseDate;
import java.time.chrono.JapaneseEra;
import java.time.temporal.ChronoField;
import java.time.temporal.ChronoUnit;
import java.time.temporal.TemporalAdjusters;

public class JapaneseChrono {
    static void p(Object o) { System.out.println(o); }

    static void tryIt(String what, Runnable r) {
        try { r.run(); p(what + ": ok"); }
        catch (RuntimeException e) { p(what + ": " + e.getClass().getSimpleName() + ": " + e.getMessage()); }
    }

    public static void main(String[] args) {
        JapaneseChronology c = JapaneseChronology.INSTANCE;
        p(c.getId() + " " + c.getCalendarType() + " " + c);
        for (JapaneseEra e : JapaneseEra.values()) {
            p(e + " " + e.getValue() + " " + e.range(ChronoField.ERA) + " " + JapaneseEra.valueOf(e.toString()) + " " + JapaneseEra.of(e.getValue()));
        }
        p(c.eras());
        LocalDate[] isos = {LocalDate.of(1873, 1, 1), LocalDate.of(1912, 7, 29), LocalDate.of(1912, 7, 30),
                            LocalDate.of(1926, 12, 24), LocalDate.of(1926, 12, 25), LocalDate.of(1989, 1, 7),
                            LocalDate.of(1989, 1, 8), LocalDate.of(2019, 4, 30), LocalDate.of(2019, 5, 1),
                            LocalDate.of(2024, 2, 29), LocalDate.of(2026, 12, 7), LocalDate.of(2100, 3, 1)};
        for (LocalDate iso : isos) {
            JapaneseDate d = JapaneseDate.from(iso);
            p(iso + " -> " + d + " era " + d.getEra() + " yoe " + d.get(ChronoField.YEAR_OF_ERA)
              + " doy " + d.get(ChronoField.DAY_OF_YEAR) + " len " + d.lengthOfYear() + "/" + d.lengthOfMonth()
              + " leap " + d.isLeapYear() + " epoch " + d.toEpochDay() + " back " + LocalDate.from(d)
              + " doyRange " + d.range(ChronoField.DAY_OF_YEAR) + " yoeRange " + d.range(ChronoField.YEAR_OF_ERA));
        }
        JapaneseDate h = c.date(JapaneseEra.HEISEI, 31, 4, 30);
        p(h + " plus 1 day " + h.plus(1, ChronoUnit.DAYS) + " plus 1 month " + h.plus(1, ChronoUnit.MONTHS) + " minus 31 years " + h.minus(31, ChronoUnit.YEARS));
        JapaneseDate r = c.date(JapaneseEra.REIWA, 1, 5, 1);
        p(r + " " + c.dateYearDay(JapaneseEra.REIWA, 1, 1) + " " + c.dateYearDay(JapaneseEra.HEISEI, 1, 1) + " " + c.date(2019, 5, 1));
        p("until " + h.until(r, ChronoUnit.DAYS) + " " + JapaneseDate.of(1989, 1, 8).until(r, ChronoUnit.MONTHS) + " " + JapaneseDate.of(1989, 1, 8).until(r));
        ChronoPeriod per = c.period(1, 2, 3);
        p(per + " " + r.plus(per) + " " + r.minus(per) + " " + per.getChronology());
        p(r.with(TemporalAdjusters.lastDayOfYear()) + " " + r.with(ChronoField.YEAR_OF_ERA, 3) + " " + r.with(ChronoField.ERA, 3));
        p(c.prolepticYear(JapaneseEra.REIWA, 7) + " " + c.prolepticYear(JapaneseEra.MEIJI, 6) + " " + c.isLeapYear(2024) + " " + c.eraOf(-1) + " " + c.eraOf(3));
        p(c.range(ChronoField.YEAR_OF_ERA) + " " + c.range(ChronoField.DAY_OF_YEAR) + " " + c.range(ChronoField.YEAR) + " " + c.range(ChronoField.ERA));
        p(c.dateEpochDay(0) + " " + c.zonedDateTime(java.time.Instant.ofEpochSecond(1556668800L), java.time.ZoneOffset.UTC));
        p(c.localDateTime(java.time.LocalDateTime.of(2019, 5, 1, 12, 30)));
        ChronoLocalDate f = c.date(LocalDate.of(1989, 1, 7));
        p(f + " " + f.getClass().getSimpleName() + " " + f.equals(JapaneseDate.of(JapaneseEra.SHOWA, 64, 1, 7)) + " " + f.compareTo(r) + " " + f.isBefore(r));
        tryIt("Heisei 31-05-01", () -> c.date(JapaneseEra.HEISEI, 31, 5, 1));
        tryIt("Showa 64-01-08", () -> JapaneseDate.of(JapaneseEra.SHOWA, 64, 1, 8));
        tryIt("Meiji 5", () -> JapaneseDate.of(1872, 12, 31));
        tryIt("Reiwa 0", () -> JapaneseDate.of(JapaneseEra.REIWA, 0, 5, 1));
        tryIt("era 4", () -> JapaneseEra.of(4));
        tryIt("era -2", () -> JapaneseEra.of(-2));
        tryIt("valueOf", () -> JapaneseEra.valueOf("Taika"));
        tryIt("Heisei 1-01-07", () -> c.dateYearDay(JapaneseEra.HEISEI, 1, 0));
        Era e = c.eraOf(2);
        p(e + " " + (e == JapaneseEra.HEISEI));
    }
}
