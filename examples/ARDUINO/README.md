## How to build BIPLAN on Arduino

BIPLAN compiler (`BCC.c`) and interpreter (`BIPLAN.c`) can run on an Arduino Mega compiling down to roughly **24 KB of flash and ~3.7 KB of RAM** leaving most of the board free for your own logic.

This guide covers setup, writing a sketch, compiling, flashing, and the
Arduino-specific limits.

## Requirements

- **Board:** Arduino Mega 2560 (tested). Uno-class boards work for tiny
  programs but the Mega's 8 KB RAM is the comfortable target.
- **arduino-cli** (or the Arduino IDE 2.x).
- The **AVR core** (`arduino:avr`).

Install the core:
```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
```

## Serial port permissions on Linux

The board appears as `/dev/ttyACM0`, owned by group `dialout`. Add yourself to
that group **once**, then log out and back in (group changes only apply to new
login sessions):

```bash
sudo usermod -a -G dialout $USER
# log out / log back in, then verify:
id -nG # must list "dialout"
```

> Do **not** run `arduino-cli` with `sudo` to work around permissions, root
> has its own `~/.arduino15` with no core installed, so it fails with
> "platform not installed". Fix the group instead.

## Compile

`arduino-cli` copies the sketch into a temporary build directory, so a relative
`../../../src` include will **not** resolve. Instead, add the repo's `src/` as an
absolute include path. Run from the **repository root**:

```bash
arduino-cli compile --fqbn arduino:avr:mega \
  --build-property "compiler.cpp.extra_flags=-I$(pwd)/src" \
  examples/ARDUINO/conditions --clean
```

`#include "BIPLAN.c"` is then found in `src/`, and its internal includes
(`BIPLAN.h` -> `BIPLAN_Defines.h` -> `interfaces/…`) resolve relative to `src/`
automatically.

> If you change a header (e.g. `BIPLAN_Bounds.h`) and the build seems stale,
> add `--clean` to force a full rebuild.

## Flash and monitor

```bash
arduino-cli upload --fqbn arduino:avr:mega -p /dev/ttyACM0 \
  examples/ARDUINO/conditions

arduino-cli monitor -p /dev/ttyACM0 -c baudrate=115200
```

The `conditions` example should print:
```
BIPLAN conditions test start...
Block if ok
```

> The monitor asserts DTR/RTS on connect, which **auto-resets** the Mega. You
> may see a garbled partial line before the clean output :) that's normal.
