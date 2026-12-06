## How to build BIPLAN on Arduino

Both BIPLAN compiler [`BCC.c`](https://github.com/gioblu/BIPLAN/blob/master/src/BCC.c) and interpreter [`BIPLAN.c`](https://github.com/gioblu/BIPLAN/blob/master/src/BIPLAN.c) run on an Arduino Mega compiling down to circa 24 KB of flash and 3.7 KB of RAM leaving a lot of resources free.

This guide covers setup, writing a sketch, compiling, flashing, and the Arduino-specific limits.

### Requirements

- An Arduino board, it was tested on Arduino Mega 2560, it may also work on UNO for tiny programs.
- `arduino-cli` or the Arduino IDE 2.x
- The AVR core (`arduino:avr`)

Install the core:
```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
```

### Serial port permissions on Linux

The board appears as `/dev/ttyACM0`, owned by group `dialout`. Add yourself to that group once, then log out and back in (group changes only apply to new login sessions):

```bash
sudo usermod -a -G dialout $USER
# log out, log back in, then verify:
id -nG # must list "dialout"
```

> Do not run `arduino-cli` with `sudo` to work around permissions, root has its own `~/.arduino15` with no core installed, so it fails with "platform not installed". Fix the group instead.

### Compile

Run the following command from the repository root:

```bash
arduino-cli compile --fqbn arduino:avr:mega \
--build-property "compiler.cpp.extra_flags=-I$(pwd)/src" \
examples/ARDUINO/conditions --clean
```
This command will compile the `examples/ARDUINO/conditions` example.

### Flash and monitor

Executing the following commands will flash the board with the compiled sketch and open the serial monitor:

```bash
arduino-cli upload --fqbn arduino:avr:mega -p /dev/ttyACM0 examples/ARDUINO/conditions
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=115200
```

The `conditions` example should print:
```
BIPLAN conditions test start...
Block if ok
```

> The monitor asserts DTR/RTS on connect, which auto-resets the Mega. You
> may see a garbled partial line before the clean output :) that's normal.
