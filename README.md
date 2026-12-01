<p align="center">
  <img src="docs/images/banner.svg" alt="ColorConverter: convert colors on Arduino, ESP8266 and ESP32" width="100%">
</p>

<p align="center">
  <a href="https://github.com/luisllamasbinaburo/Arduino-ColorConverter/actions/workflows/ci.yml"><img src="https://github.com/luisllamasbinaburo/Arduino-ColorConverter/actions/workflows/ci.yml/badge.svg" alt="CI"></a>
  <a href="https://www.arduino.cc/reference/en/libraries/colorconverter/"><img src="https://img.shields.io/badge/Arduino-Library%20Manager-00979D?logo=arduino&logoColor=white" alt="Arduino Library Manager"></a>
  <img src="https://img.shields.io/badge/platforms-AVR%20%7C%20ESP8266%20%7C%20ESP32%20%7C%20any-blue" alt="Platforms">
  <img src="https://img.shields.io/badge/status-deprecated-lightgrey" alt="Deprecated">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache%202.0-green" alt="License"></a>
</p>

> [!WARNING]
> **This library is deprecated.** It gets bug fixes but no new features. For new ESP8266 / ESP32 projects use **[ESP-Color](https://github.com/luisllamasbinaburo/ESP-Color)**. It has a `Color` class, RGB565/RGB332, blending, alpha and palettes.
> ColorConverter is still fine on small boards like the Arduino UNO, or when you only need a couple of conversions.

**ColorConverter** converts colors between **RGB**, **HSV**, **HSL**, **hex strings** and **color temperature** (kelvin). It is a handful of static functions: include the header and call them.

The typical use is an RGB LED or an LED strip. Raw RGB is awkward for effects. A rainbow is one loop over the *hue*, and fading is one loop over the *value*. "Warm white" is just 2700 K.

```cpp
uint8_t r, g, b;
ColorConverter::HsvToRgb(0.5, 1.0, 1.0, r, g, b);   // cyan -> 0, 255, 255
ColorConverter::TemperatureToRgb(2700, r, g, b);    // warm white
ColorConverter::HexToRgb("#FF8000", r, g, b);       // orange -> 255, 128, 0
```

**Features**

- **Five formats**: RGB, HSV, HSL, hex (`"#RRGGBB"`, `"#RGB"`) and color temperature from 1000 K to 40000 K.
- **No object, no setup**: static functions, results returned by reference.
- **Any board**: no dependencies, plain C++. Tested on PC and compiled for AVR, ESP8266 and ESP32 in CI.
- **Round trips are exact**: RGB → HSV/HSL → RGB gives back the same color, also with the 32-bit `double` of 8-bit boards.

---

## Contents

- [Installation](#installation)
- [Quick start](#quick-start)
- [How it works](#how-it-works)
- [Wiring an RGB LED](#wiring-an-rgb-led)
- [Examples](#examples)
- [Reference](#reference)
- [Tips and limitations](#tips-and-limitations)
- [Tests and image generator](#tests-and-image-generator)
- [License](#license)

---

## Installation

**Arduino IDE**: open *Tools → Manage Libraries…*, search for **ColorConverter** and install it.

**ZIP**: download this repository as a ZIP and use *Sketch → Include Library → Add .ZIP Library…*.

**PlatformIO**: add it to `platformio.ini`:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-ColorConverter.git
```

Then include the header:

```cpp
#include <ColorConverterLib.h>
```

---

## Quick start

No hardware needed. Upload this and open the Serial Monitor at 115200 baud:

```cpp
#include <ColorConverterLib.h>

void setup()
{
	Serial.begin(115200);

	// RGB -> HSV
	double hue, saturation, value;
	ColorConverter::RgbToHsv(50, 100, 150, hue, saturation, value);
	Serial.print("Hue: ");
	Serial.print(hue * 360); // hue is 0.0 - 1.0, multiply by 360 for degrees
	Serial.println(" degrees");

	// HSV -> RGB: a pure yellow
	uint8_t red, green, blue;
	ColorConverter::HsvToRgb(1 / 6.0, 1.0, 1.0, red, green, blue);
	Serial.print(red);
	Serial.print(", ");
	Serial.print(green);
	Serial.print(", ");
	Serial.println(blue); // 255, 255, 0

	// RGB -> hex string
	String hex;
	ColorConverter::RgbToHex(red, green, blue, hex);
	Serial.println(hex); // FFFF00
}

void loop()
{
}
```

To see the colors for real, wire an RGB LED ([below](#wiring-an-rgb-led)) and open the [RainbowRgbLed](examples/RainbowRgbLed/RainbowRgbLed.ino) example.

---

## How it works

RGB is the hub. Every format converts to and from RGB, except color temperature, which only converts to RGB. To go from HSV to HSL, go through RGB.

<p align="center">
  <img src="docs/images/conversions.svg" alt="RGB in the center, connected to HSV, HSL, HEX and KELVIN with the name of each function" width="100%">
</p>

Each box shows the same steel blue converted by the library (the temperature box shows 2700 K). The **ranges** of each format:

| Format | Values | Range |
|---|---|---|
| RGB | `uint8_t red, green, blue` | 0 ... 255 |
| HSV | `double hue, saturation, value` | 0.0 ... 1.0 |
| HSL | `double hue, saturation, lightness` | 0.0 ... 1.0 |
| Hex | `String` / `const char*` | `"#RRGGBB"`, `"RRGGBB"`, `"#RGB"`, `"RGB"` |
| Temperature | `long kelvin` | 1000 ... 40000 |

**Hue is 0.0 – 1.0, not 0 – 360.** 0.0 is red, 1/3 green, 2/3 blue and 1.0 is red again. Multiply by 360 to get degrees.

### HSV or HSL?

Both describe a color by its hue, but they handle brightness differently:

<p align="center">
  <img src="docs/images/color_spaces.svg" alt="Three grids of colors: HSV with saturation from 0 to 1, HSV with value from 0 to 1, and HSL with lightness from 0 to 1" width="100%">
</p>

- **HSV**: `value = 1` is the brightest the color can be. Lowering `saturation` mixes in white, lowering `value` mixes in black. This is the one for **LEDs**: hue picks the color, value is the brightness.
- **HSL**: the pure color sits at `lightness = 0.5`. Above it fades to white, below to black. This is the model used by CSS and many color pickers.

### Color temperature

`TemperatureToRgb()` gives the color of a black body at that temperature. It uses [Tanner Helland's approximation](https://tannerhelland.com/2012/09/18/convert-temperature-rgb-algorithm-code.html), which is good for lighting effects but not for color science.

<p align="center">
  <img src="docs/images/temperature.svg" alt="Color bar from orange at 1000 K to white at 6600 K and blue-white at 12000 K, with the red, green and blue curves below" width="100%">
</p>

Below 6600 K red is always 255. Above it blue is always 255.

---

## Wiring an RGB LED

The LED examples drive a **common cathode** RGB LED with three PWM pins and a 220 Ω resistor per color.

<p align="center">
  <img src="docs/images/wiring.svg" alt="Arduino UNO pins 9, 10 and 11 to the R, G and B legs of an RGB LED through 220 ohm resistors, and GND to the long leg" width="85%">
</p>

| Board | Red | Green | Blue | Common (long leg) |
|---|---|---|---|---|
| Arduino UNO / Nano | 9 | 10 | 11 | GND |
| ESP8266 (NodeMCU, Wemos D1 mini) | GPIO14 (D5) | GPIO12 (D6) | GPIO13 (D7) | GND |
| ESP32 | GPIO25 | GPIO26 | GPIO27 | GND |

The legs of a typical 4-leg RGB LED are, from the flat side: **R, common (longest), G, B**. Check your LED's datasheet, some are different.

For a **common anode** LED, connect the long leg to 5 V (3.3 V on ESP boards) and set `COMMON_ANODE = true` in the example. It inverts the values.

---

## Examples

| Example | What it shows | Hardware |
|---|---|---|
| [BasicConversions](examples/BasicConversions/BasicConversions.ino) | Every conversion, printed to the Serial Monitor | None |
| [RainbowRgbLed](examples/RainbowRgbLed/RainbowRgbLed.ino) | Cycle through all hues with `HsvToRgb()` | RGB LED |
| [ColorTemperature](examples/ColorTemperature/ColorTemperature.ino) | Fade from candle light to cold daylight with `TemperatureToRgb()` | RGB LED |
| [HexFromSerial](examples/HexFromSerial/HexFromSerial.ino) | Type `#FF8800` in the Serial Monitor and the LED shows it | RGB LED |

---

## Reference

All functions are `static` members of `ColorConverter`. Inputs go first, results are written to the reference parameters at the end.

### To RGB

| Function | Description |
|---|---|
| `HsvToRgb(double hue, double saturation, double value, uint8_t &red, uint8_t &green, uint8_t &blue)` | HSV to RGB. Hue wraps around (`1.25` = `0.25`), saturation and value are clamped to 0.0 – 1.0. |
| `HslToRgb(double hue, double saturation, double lightness, uint8_t &red, uint8_t &green, uint8_t &blue)` | HSL to RGB. Same rules as `HsvToRgb()`. |
| `HexToRgb(const char *hex, uint8_t &red, uint8_t &green, uint8_t &blue)` | Hex string to RGB. Accepts `"#RRGGBB"`, `"RRGGBB"`, `"#RGB"` and `"RGB"`, upper or lower case. |
| `HexToRgb(const String &hex, uint8_t &red, uint8_t &green, uint8_t &blue)` | Same, from an Arduino `String`. |
| `TemperatureToRgb(long kelvin, uint8_t &red, uint8_t &green, uint8_t &blue)` | Color temperature to RGB. `kelvin` is clamped to 1000 – 40000. |

### From RGB

| Function | Description |
|---|---|
| `RgbToHsv(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &value)` | RGB to HSV, all results 0.0 – 1.0. Greys return hue 0 and saturation 0. |
| `RgbToHsl(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &lightness)` | RGB to HSL, all results 0.0 – 1.0. |
| `RgbToHex(uint8_t red, uint8_t green, uint8_t blue, String &hex)` | RGB to a 6-digit uppercase hex string **without** `#`, e.g. `"FF8000"`. |

---

## Tips and limitations

- **Hue in degrees**: divide by 360 when you call (`HsvToRgb(200 / 360.0, ...)`) and multiply by 360 when you read.
- **Invalid hex strings** are not reported: characters that are not hex digits stop the parsing, and an empty string gives black.
- **Floating point**: the HSV/HSL functions use `double`. On AVR boards (UNO, Nano, Mega) `double` is a 32-bit float. That is accurate enough, but floating point is slow on an 8-bit chip. It is fine for a few LEDs, but too slow to convert every pixel of a display every frame.
- **Memory**: the library has no state and uses no RAM of its own. `RgbToHex()` and the `String` overload of `HexToRgb()` use `String`.
- **Perceived brightness**: the eye is not linear, so `value = 0.5` looks brighter than half. For smooth fades add gamma correction, for example with [Arduino-GammaCorrection](https://github.com/luisllamasbinaburo/Arduino-GammaCorrection).
- **ESP8266**: older cores use a PWM range of 0 – 1023. The examples call `analogWriteRange(255)` so the RGB values can be used as they are.

---

## Tests and image generator

The library logic runs on a PC, so it is tested without a board. The tests check known colors, the rounding, every RGB → HSV/HSL → RGB round trip, the temperature limits and hex parsing.

```sh
cmake -S extras/test -B build/test
cmake --build build/test --config Release
ctest --test-dir build/test -C Release
```

Or with g++ directly:

```sh
g++ -std=c++11 -Wall -I extras/test/mock -I src src/ColorConverterLib.cpp extras/test/tests.cpp -o tests && ./tests
```

Every image in this README is generated by [`tools/generator`](tools/generator) with the real library code. See its README to rebuild them.

The [CI](.github/workflows/ci.yml) runs the tests (C++11, 17 and 20), compiles every example for Arduino UNO, ESP8266 and ESP32, and runs Arduino Lint.

---

## License

[Apache License 2.0](LICENSE). Made by [Luis Llamas](https://www.luisllamas.es). Read more (in Spanish) at [luisllamas.es](https://www.luisllamas.es/libreria-arduino-colorconverter/).
