# Changelog

## 1.2.0

Maintenance release. The library stays deprecated in favor of [ESP-Color](https://github.com/luisllamasbinaburo/ESP-Color), but this version fixes its bugs. Existing sketches keep compiling.

**Fixed**

- `RgbToHex()` wrote 7 bytes into a 6-byte buffer, which could corrupt memory.
- `TemperatureToRgb()` returned wrong colors near 6600 K and below 1000 K. Values outside the 0-255 range wrapped around instead of being clamped. It now clamps the input to 1000 K - 40000 K and each channel to 0-255, and it no longer loses precision to integer division.
- `HsvToRgb()` and `HslToRgb()` truncated instead of rounding, so for example `0.5` became 127 instead of 128. RGB -> HSV/HSL -> RGB now gives back the same color.
- `HsvToRgb()` and `HslToRgb()` accept any hue (it wraps around, so `1.25` is the same as `0.25`) and clamp saturation, value and lightness to 0.0-1.0.
- The example passed `lightness` to `HsvToRgb()` instead of `value`.
- Typo in the include guard. Removed the include of the old `WProgram.h`.

**Changed**

- `TemperatureToRgb()` takes a `long`, so temperatures above 32767 K also work on 8-bit boards.
- `HexToRgb()` takes `const char*` or `const String&`, and accepts the short form `"#RGB"`.
- `keywords.txt` lists every function.
- Examples rewritten in English: `BasicConversions` (was `ColorConverter`), `RainbowRgbLed`, `ColorTemperature` and `HexFromSerial`.
- Added `library.json` for PlatformIO, unit tests, CI, and an image generator for the README.

## 1.1.0

Added `HexToRgb()` and `RgbToHex()`.

## 1.0.0

First release.
