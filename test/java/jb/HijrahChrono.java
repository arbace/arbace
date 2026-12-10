/*
 * @test
 * @summary JB2: java.time.chrono's Hijrah calendar (Umm al-Qura, its configuration resource): dates to and
 *          from ISO, the era, month lengths, the variant's range limits and its out-of-range errors,
 *          plus/minus/until and periods
 */
import java.time.LocalDate;
import java.time.chrono.ChronoPeriod;
import java.time.chrono.Chronology;
import java.time.chrono.HijrahChronology;
import java.time.chrono.HijrahDate;
import java.time.chrono.HijrahEra;
import java.time.temporal.ChronoField;
import java.time.temporal.ChronoUnit;
import java.time.temporal.TemporalAdjusters;

public class HijrahChrono {
    static void p(Object o) { System.out.println(o); }

    static void tryIt(String what, Runnable r) {
        try { r.run(); p(what + ": ok"); }
        catch (RuntimeException e) { p(what + ": " + e.getClass().getSimpleName() + ": " + e.getMessage()); }
    }

    public static void main(String[] args) {
        HijrahChronology c = HijrahChronology.INSTANCE;
        p(c.getId() + " " + c.getCalendarType() + " " + c + " " + (Chronology.of("Hijrah-umalqura") == c) + " " + (Chronology.of("islamic-umalqura") == c));
        p(HijrahEra.AH + " " + HijrahEra.AH.getValue() + " " + HijrahEra.of(1) + " " + c.eras() + " " + HijrahEra.AH.range(ChronoField.ERA));
        p(c.range(ChronoField.YEAR) + " " + c.range(ChronoField.YEAR_OF_ERA) + " " + c.range(ChronoField.DAY_OF_MONTH)
          + " " + c.range(ChronoField.DAY_OF_YEAR) + " " + c.range(ChronoField.ALIGNED_WEEK_OF_MONTH) + " " + c.range(ChronoField.EPOCH_DAY));
        LocalDate[] isos = {LocalDate.of(1882, 11, 12), LocalDate.of(1900, 1, 1), LocalDate.of(1970, 1, 1),
                            LocalDate.of(2000, 3, 1), LocalDate.of(2023, 3, 23), LocalDate.of(2024, 4, 9),
                            LocalDate.of(2026, 12, 7), LocalDate.of(2076, 11, 16)};
        for (LocalDate iso : isos) {
            HijrahDate d = HijrahDate.from(iso);
            p(iso + " -> " + d + " " + d.getEra() + " y " + d.get(ChronoField.YEAR) + " m " + d.get(ChronoField.MONTH_OF_YEAR)
              + " d " + d.get(ChronoField.DAY_OF_MONTH) + " doy " + d.get(ChronoField.DAY_OF_YEAR) + " dow " + d.get(ChronoField.DAY_OF_WEEK)
              + " len " + d.lengthOfMonth() + "/" + d.lengthOfYear() + " leap " + d.isLeapYear() + " back " + LocalDate.from(d)
              + " " + d.range(ChronoField.DAY_OF_MONTH));
        }
        HijrahDate a = HijrahDate.of(1445, 9, 1);
        p(a + " " + LocalDate.from(a) + " +29d " + a.plus(29, ChronoUnit.DAYS) + " +1m " + a.plus(1, ChronoUnit.MONTHS) + " -1y " + a.minus(1, ChronoUnit.YEARS)
          + " +10w " + a.plus(10, ChronoUnit.WEEKS) + " +1dec " + a.plus(1, ChronoUnit.DECADES));
        HijrahDate b = c.date(1448, 6, 17);
        p("until " + a.until(b, ChronoUnit.DAYS) + " " + a.until(b, ChronoUnit.MONTHS) + " " + a.until(b) + " " + b.until(a));
        ChronoPeriod per = c.period(2, 3, 4);
        p(per + " " + a.plus(per) + " " + a.minus(per) + " " + per.normalized());
        p(a.with(TemporalAdjusters.lastDayOfMonth()) + " " + a.with(TemporalAdjusters.firstDayOfNextYear()) + " " + a.with(ChronoField.DAY_OF_YEAR, 354));
        p(c.dateYearDay(1446, 354) + " " + c.dateEpochDay(20000) + " " + c.date(HijrahEra.AH, 1400, 1, 1) + " " + c.isLeapYear(1445) + " " + c.isLeapYear(1446));
        p(c.prolepticYear(HijrahEra.AH, 1300) + " " + c.eraOf(1) + " " + c.localDateTime(java.time.LocalDateTime.of(2024, 4, 9, 18, 0)));
        p(HijrahDate.of(1300, 1, 1) + " = " + LocalDate.from(HijrahDate.of(1300, 1, 1)) + "; " + HijrahDate.of(1600, 12, 29) + " = " + LocalDate.from(HijrahDate.of(1600, 12, 29)));
        tryIt("1299-12-29", () -> HijrahDate.of(1299, 12, 29));
        tryIt("1601-01-01", () -> HijrahDate.of(1601, 1, 1));
        tryIt("ISO 1882-11-11", () -> HijrahDate.from(LocalDate.of(1882, 11, 11)));
        tryIt("ISO 2076-11-17", () -> HijrahDate.from(LocalDate.of(2076, 11, 17)));
        tryIt("1445-13-01", () -> HijrahDate.of(1445, 13, 1));
        tryIt("1445-09-31", () -> HijrahDate.of(1445, 9, 31));
        tryIt("1600-12-29 +1 day", () -> HijrahDate.of(1600, 12, 29).plus(1, ChronoUnit.DAYS));
        tryIt("1300-01-01 -1 day", () -> HijrahDate.of(1300, 1, 1).minus(1, ChronoUnit.DAYS));
        tryIt("era 0", () -> HijrahEra.of(0));
        tryIt("Hijrah-foo", () -> Chronology.of("Hijrah-foo"));
    }
}
