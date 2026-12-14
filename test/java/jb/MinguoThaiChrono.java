/*
 * @test
 * @summary JB2: java.time.chrono's Minguo and Thai Buddhist calendars: dates to and from ISO, their eras
 *          (BEFORE_ROC/ROC, BEFORE_BE/BE) and boundaries, years of era across them, plus/minus/until and periods
 */
import java.time.LocalDate;
import java.time.chrono.ChronoLocalDate;
import java.time.chrono.Chronology;
import java.time.chrono.MinguoChronology;
import java.time.chrono.MinguoDate;
import java.time.chrono.MinguoEra;
import java.time.chrono.ThaiBuddhistChronology;
import java.time.chrono.ThaiBuddhistDate;
import java.time.chrono.ThaiBuddhistEra;
import java.time.temporal.ChronoField;
import java.time.temporal.ChronoUnit;

public class MinguoThaiChrono {
    static void p(Object o) { System.out.println(o); }

    static void tryIt(String what, Runnable r) {
        try { r.run(); p(what + ": ok"); }
        catch (RuntimeException e) { p(what + ": " + e.getClass().getSimpleName() + ": " + e.getMessage()); }
    }

    static void show(Chronology c, LocalDate iso) {
        ChronoLocalDate d = c.date(iso);
        p(iso + " -> " + d + " era " + d.getEra() + " yoe " + d.get(ChronoField.YEAR_OF_ERA) + " y " + d.get(ChronoField.YEAR)
          + " pm " + d.getLong(ChronoField.PROLEPTIC_MONTH) + " leap " + d.isLeapYear() + " len " + d.lengthOfYear()
          + " back " + LocalDate.from(d) + " epoch " + d.toEpochDay());
    }

    public static void main(String[] args) {
        MinguoChronology m = MinguoChronology.INSTANCE;
        ThaiBuddhistChronology t = ThaiBuddhistChronology.INSTANCE;
        p(m.getId() + " " + m.getCalendarType() + " " + m.eras() + " " + MinguoEra.of(0) + " " + MinguoEra.ROC.getValue());
        p(t.getId() + " " + t.getCalendarType() + " " + t.eras() + " " + ThaiBuddhistEra.of(0) + " " + ThaiBuddhistEra.BE.getValue());
        LocalDate[] isos = {LocalDate.of(-543, 1, 1), LocalDate.of(-542, 12, 31), LocalDate.of(1, 1, 1), LocalDate.of(1910, 6, 30),
                            LocalDate.of(1911, 12, 31), LocalDate.of(1912, 1, 1), LocalDate.of(1941, 12, 31), LocalDate.of(2000, 2, 29),
                            LocalDate.of(2026, 12, 7)};
        for (LocalDate iso : isos) { show(m, iso); show(t, iso); }
        MinguoDate md = MinguoDate.of(115, 12, 7);
        p(md + " " + md.plus(1, ChronoUnit.CENTURIES) + " " + md.minus(115, ChronoUnit.YEARS) + " " + md.minus(116, ChronoUnit.YEARS)
          + " " + md.with(ChronoField.YEAR_OF_ERA, 1) + " " + md.with(ChronoField.ERA, 0) + " " + md.until(MinguoDate.of(1, 1, 1)));
        ThaiBuddhistDate td = ThaiBuddhistDate.of(2569, 12, 7);
        p(td + " " + td.plus(3, ChronoUnit.MONTHS) + " " + td.minus(2, ChronoUnit.WEEKS) + " " + td.with(ChronoField.ERA, 0) + " " + td.until(ThaiBuddhistDate.of(1, 1, 1), ChronoUnit.DAYS)
          + " " + td.until(ThaiBuddhistDate.of(2500, 1, 1)));
        p(m.date(MinguoEra.BEFORE_ROC, 1, 1, 1) + " " + m.dateYearDay(MinguoEra.ROC, 1, 366) + " " + m.prolepticYear(MinguoEra.BEFORE_ROC, 1) + " " + m.isLeapYear(89));
        p(t.date(ThaiBuddhistEra.BEFORE_BE, 1, 1, 1) + " " + t.dateYearDay(2567, 60) + " " + t.prolepticYear(ThaiBuddhistEra.BEFORE_BE, 1) + " " + t.isLeapYear(2567));
        p(m.range(ChronoField.YEAR_OF_ERA) + " " + m.range(ChronoField.YEAR) + " " + m.range(ChronoField.PROLEPTIC_MONTH));
        p(t.range(ChronoField.YEAR_OF_ERA) + " " + t.range(ChronoField.YEAR) + " " + t.range(ChronoField.PROLEPTIC_MONTH));
        p(m.period(1, 2, 3) + " " + md.plus(m.period(1, 2, 3)) + " " + td.minus(t.period(10, 0, 1)));
        p(MinguoDate.from(td) + " " + ThaiBuddhistDate.from(md) + " " + md.isEqual(ThaiBuddhistDate.from(md)) + " " + md.equals(ThaiBuddhistDate.from(md)));
        tryIt("Minguo 115-02-30", () -> MinguoDate.of(115, 2, 30));
        tryIt("Minguo era 2", () -> MinguoEra.of(2));
        tryIt("Thai era -1", () -> ThaiBuddhistEra.of(-1));
        tryIt("Thai BE 0", () -> t.date(ThaiBuddhistEra.BE, 0, 1, 1));
        tryIt("Minguo wrong era", () -> m.date(ThaiBuddhistEra.BE, 1, 1, 1));
    }
}
