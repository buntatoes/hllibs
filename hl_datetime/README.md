# hl_datetime

Proleptic Gregorian date, time, timezone, duration, range, and standard date-time formatting library for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- Value types: `Date`, `TimeOfDay`, `DateTime` (with `offset_sec: I32`), `Duration`, `IsoWeek`, `DateRange`, `DateTimeRange`, and `@[repr(I32)]` `Weekday` (`0` = Sunday .. `6` = Saturday).
- `@[nogc]` calendar and timestamp math: `is_leap_year`, `days_in_month`, `weekday`, `day_of_year`, `iso_week`, `nth_weekday_of_month`, `last_weekday_of_month`, `add_business_days`, `business_days_between`, `start_of_week`, `end_of_week`, `start_of_year`, `end_of_year`, `from_unix_ms`, `to_unix_ms`, `from_unix_ns`, `to_unix_ns`, `add_seconds`, `add_days`, `add_months`, `add_years`, `add_duration`, `diff`, `to_utc`, `with_offset`, and `now_utc`.
- Validated constructors: `make_date`, `make_time`, `make_datetime`, `datetime_from_parts`, and `from_iso_week`.
- RFC 8536 TZif v1/v2/v3 binary parser (`parse_tzif`), POSIX TZ rule parser/evaluator (`parse_posix_tz`), host zoneinfo loader (`load_timezone`), and a bundled static IANA timezone table (`builtin_timezone`, `builtin_timezone_names`) covering 52 major global timezones with automatic offline fallback.
- Timezone queries and conversions: `offset_at`, `is_dst_at`, `abbr_at`, `to_timezone`, and `from_local_in_timezone`.
- Standard and custom formatting/parsing: RFC 3339 (`parse_rfc3339`, `format_rfc3339`), RFC 9110 HTTP-date (`parse_http_date`, `format_http_date`), RFC 2822 (`parse_rfc2822`, `format_rfc2822`), strftime/strptime patterns (`format_pattern`, `parse_pattern`), ISO 8601 durations (`parse_iso_duration`, `format_iso_duration`), and human-readable durations (`format_human_duration`).

## Usage

```h
import "hl_datetime" as dt
import "std/result" as result

def example() -> Void
  match dt.parse_rfc3339("2026-03-15T14:30:00+05:30")
  when .ok(t)
    _ = dt.to_utc(t)
    _ = dt.format_rfc2822(t)
    match dt.load_timezone("America/New_York")
    when .ok(ny)
      _ = dt.to_timezone(t, ny)
    when .err(_)
      _ = 0
    end
  when .err(_)
    _ = 0
  end
end
```

## Testing

```sh
make test
```
