# 🚌 buss-display

An ESP32-S3-Zero powered departure board showing the next buses from
**Norra Sköndal** in Stockholm — live, straight from SL's realtime API.

```
Norra Sköndal
------------------------
172  Hallunda cent    Nu
807  Brandbergens     Nu
802  Tyresö centru  2min
181  Farsta strand  5min
875  Tyresö kyrka   9min
```

## How it works

```
┌──────────────┐   HTTPS GET every ~30 s   ┌─────────────────────┐
│ ESP32-S3-Zero │ ────────────────────────► │  SL Transport API   │
│  + display    │ ◄──────────────────────── │  (free, no API key) │
└──────────────┘   JSON: next departures    └─────────────────────┘
```

The board polls the [SL Transport API](https://www.trafiklab.se/api/our-apis/sl/transport/)
(Trafiklab open data — **no API key required**) and renders the ten next
bus departures with SL's own pre-computed countdown strings, the same
ones shown on the physical signs: `Nu`, `5 min`, or a clock time like `17:42`.

### The one request that powers everything

```
GET https://transport.integration.sl.se/v1/sites/1810/departures?transport=BUS&forecast=90
```

| Piece | Meaning |
|---|---|
| `1810` | Site ID for Norra Sköndal (from `/v1/sites`) |
| `transport=BUS` | Buses only |
| `forecast=90` | Look-ahead window in minutes |

Only three fields per departure are kept:

| Field | Example | Used for |
|---|---|---|
| `line.designation` | `802`, `812C` | Line column |
| `destination` | `Gullmarsplan` | Destination column |
| `display` | `Nu`, `5 min`, `17:42` | Time-left column |

## Repo contents

| File | Purpose |
|---|---|
| [`fetch_departures.py`](fetch_departures.py) | Reference implementation of the fetch + render loop. Mirrors exactly what the firmware will do. |

Try it:

```bash
python3 fetch_departures.py
```

## Field notes from the API investigation

- **No auth, no secrets** — SL Transport is open data under fair use.
  The deprecated `api.sl.se` APIs (dead since 2024) needed keys; most
  old tutorials point there. Anything not on
  `transport.integration.sl.se` is outdated.
- **Cancelled buses are filtered before truncating to 10 rows**, so
  dropped departures are backfilled by later ones.
- **`stop_point.designation` is optional** — Norra Sköndal has no
  platform letters, so the parser must not assume the field exists.
- **`direction_code` is per line, not geographic** — city-bound buses
  appear under both codes depending on the line. Filter by destination
  whitelist if you only want one direction.
- **Line names aren't all digits** (`812C`), and destination names can
  be 20+ chars (`Brandbergens centrum`) — columns truncate accordingly.

## Roadmap

- [x] Investigate & verify the data source
- [x] Reference fetch + render implementation
- [ ] ESP32-S3-Zero firmware (Wi-Fi + HTTP + ArduinoJson filtered parse)
- [ ] Pick and drive a display (e-paper / OLED / LED matrix)
- [ ] Case & mounting
