# Nulllab AQ01 Arduino Lib

English | [简体中文](README.zh-CN.md)

## Overview

**Nulllab AQ01 Arduino Lib** (`nulllab_aq01`) is an Arduino library for the **AQ01** air quality sensor module. The host accesses the module over I2C (default address `0x42`). The module exposes TVOC, formaldehyde (CH₂O) and CO₂ as 16-bit integers at fixed registers; the driver reads those registers and converts them into the commonly used units (`mg/m³` and `ppm`).

Key features:

- Reads three measurements: TVOC, CH₂O and CO₂;
- Applies the module's raw-value scaling: TVOC and CH₂O are reported in milli-mg/m³ and converted to mg/m³, while CO₂ is reported directly in ppm;
- Configurable I2C address;
- Header-only C++ implementation with no dynamic memory allocation, built on cyf (cyfney-cpp).

**Warm-up required:** After the first power-up, let the sensor warm up for **at least 5–10 minutes**. Values may drift or remain unchanged during this period; collect readings only once they have stabilized. The same warm-up applies after a power-off and power-on cycle.

## Hardware Requirements

### Hardware

- An AQ01 air quality sensor module;
- Any Arduino-compatible board with an I2C bus.

### Wiring

The AQ01 module connects to the host over I2C. A typical wiring (UNO shown as an example):

| AQ01 module | Host board (UNO example) |
| ----------- | ------------------------ |
| VCC         | 5V                       |
| GND         | GND                      |
| SDA         | A4                       |
| SCL         | A5                       |

> For other boards, refer to their own I2C pin definitions. The module's default I2C address is `0x42`; if the address has been changed, pass the custom address when constructing the `Aq01` object.

## Installation

This library depends on [cyfney-cpp](https://github.com/cyfney/cyfney-cpp-arduino) (the cyf base library, version 5.3.0 or later). Install both libraries yourself through the Arduino Library Manager:

1. In the Arduino IDE, open **Tools → Manage Libraries**;
2. Search for `cyfney-cpp` and install the cyf base library;
3. Search for `nulllab_aq01` and install this library;
4. Once installed, `#include "nulllab_aq01.h"` in your sketch to start using it.

> If you use arduino-cli or PlatformIO, install both `cyfney-cpp` and `nulllab_aq01` before compiling.

## Example

The bundled example `examples/aq01/aq01.ino` reads and prints all three measurements once per second — it is the best place to start. Open it in the Arduino IDE via **File → Examples → nulllab_aq01 → aq01**, or browse the source directly: [examples/aq01/aq01.ino](examples/aq01/aq01.ino).

### How it works

- `setup()` starts the serial port at 115200 bps and initializes the I2C bus with `Wire.begin()`. The `Aq01` object is constructed with the global `Wire` instance and the default address `0x42`;
- `loop()` calls `tvoc_mg_m3()`, `ch2o_mg_m3()` and `co2_ppm()` in turn, prints the results, then waits one second.

### Expected serial output (115200 bps)

```text
00.00.00.000 I aq01.ino:20 setup] AQ01 demo
00.00.00.001 I aq01.ino:21 setup] start measuring...
00.00.00.004 I aq01.ino:23 loop] TVOC: 0.005 mg/m3, CH2O: 0.001 mg/m3, CO2: 364 ppm
00.00.01.011 I aq01.ino:23 loop] TVOC: 0.005 mg/m3, CH2O: 0.001 mg/m3, CO2: 364 ppm
...
00.09.43.470 I aq01.ino:23 loop] TVOC: 0.037 mg/m3, CH2O: 0.011 mg/m3, CO2: 390 ppm
00.09.44.474 I aq01.ino:23 loop] TVOC: 0.032 mg/m3, CH2O: 0.009 mg/m3, CO2: 386 ppm
```

> The numbers above are illustrative only; actual readings depend on the sensor and the environment. The log format (timestamp, level, source line) comes from cyf's logging module.

## Configuration and API

### I2C address

The default address is `0x42`. If the module's address was changed, pass it to the constructor:

```cpp
nulllab::Aq01 aq01(Wire, 0x43);  // custom I2C address
```

### Measurements and registers

| Measurement | Register | Raw type / unit      | Returned value        |
| ----------- | -------- | -------------------- | --------------------- |
| TVOC        | `0x10`   | `uint16_t`, 0.001 mg/m³ | `float`, mg/m³     |
| CH₂O        | `0x12`   | `uint16_t`, 0.001 mg/m³ | `float`, mg/m³     |
| CO₂         | `0x14`   | `uint16_t`, ppm      | `uint16_t`, ppm       |

TVOC and CH₂O raw values are multiplied by `0.001` to convert from milli-mg/m³ to mg/m³. CO₂ is returned as-is.

### API

| Method                                          | Description                                                |
| ----------------------------------------------- | ---------------------------------------------------------- |
| `Aq01(TwoWire& wire, uint8_t address = 0x42)`   | Constructor; takes the I2C instance and the device address |
| `tvoc_mg_m3()`                                  | Read the TVOC concentration in mg/m³                       |
| `ch2o_mg_m3()`                                  | Read the formaldehyde (CH₂O) concentration in mg/m³        |
| `co2_ppm()`                                     | Read the CO₂ concentration in ppm                          |

## Troubleshooting

**Q: Readings drift or look wrong right after power-on?**

The AQ01 sensor needs a warm-up period. After the first power-up, wait **at least 5–10 minutes**; values may drift or stay unchanged during warm-up, so collect readings only once they have stabilized. The same applies after a power-off and power-on cycle.

**Q: Readings look wrong or do not change?**

Confirm that the module is powered correctly and that SDA/SCL are wired to the host board's I2C pins (A4/A5 on an UNO). Check that the address passed to the constructor matches the module (default `0x42`).

**Q: I2C bus scan cannot find `0x42`?**

Check VCC/GND/SDA/SCL wiring and the 5V supply, confirm the host board's I2C pins, and verify whether the module's address has been changed.

**Q: The I2C read fails and the sketch stops?**

The underlying cyf I2C helper treats a failed transmission or a short read as fatal and calls `abort()`. If the sketch halts on a measurement call, the problem is the I2C link rather than the value conversion.

**Q: Nothing at all on the serial monitor?**

The example uses a 115200 bps baud rate — make sure the serial monitor matches.

## Project Layout

```text
nulllab_aq01/
├── src/nulllab_aq01.h      # Library source (header-only)
├── examples/aq01/aq01.ino  # Basic measurement example
├── library.properties      # Arduino library metadata
├── LICENSE                 # License
├── README.md               # English documentation
└── README.zh-CN.md         # Chinese documentation
```

## License

This project is released under the [MIT License](LICENSE).
