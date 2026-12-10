# hl_datetime

Proleptic Gregorian date, time, fixed-offset datetime, duration, RFC 3339, and HTTP-date library for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- Value types: `Date`, `TimeOfDay`, `DateTime` (with `offset_sec: I32`), `Duration`, `IsoWeek`, and `@[repr(I32)]` `Weekday` (`0` = Sunday .. `6` = Saturday).
- `@[nogc]` calendar and timestamp math: `is_leap_year`, `days_in_month`, `weekday`, `day_of_year`, `iso_week`, `from_unix_ms`, `to_unix_ms`, `add_seconds`, `add_days`, `add_duration`, `diff`, `to_utc`, `with_offset`, `now_utc`.
- Validated constructors (`make_date`, `make_time`, `make_datetime`, `datetime_from_parts`).
- RFC 3339 parsing and formatting (`parse_rfc3339`, `format_rfc3339` with `Z`, `+HH:MM`, `-HH:MM`, and fractional milliseconds) and RFC 9110 IMF-fixdate formatting (`format_http_date`).

## Usage

```h
import "hl_datetime" as dt
import "std/result" as result

def example() -> Void
  match dt.parse_rfc3339("2026-03-15T14:30:00+05:30")
  when .ok(t)
    _ = dt.to_utc(t)
    _ = dt.format_http_date(t)
  when .err(_)
    _ = 0
  end
end
```

## Testing

```sh
make test
```
