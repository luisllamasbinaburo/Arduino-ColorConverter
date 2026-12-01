# Image generator

Builds the SVG images used in the main README with the **real** ColorConverter code. Every color in `docs/images` comes from `HsvToRgb`, `HslToRgb`, `TemperatureToRgb`, `RgbToHex`...

The library is compiled on your PC against the small Arduino mock in [`extras/test/mock`](../../extras/test/mock). No board needed.

## Build and run

From the root of the repository:

```sh
cmake -S tools/generator -B build/generator
cmake --build build/generator --config Release
```

Windows (Visual Studio):

```sh
build/generator/Release/generator.exe docs/images
```

Linux / macOS:

```sh
build/generator/generator docs/images
```

It writes:

| File | What it shows |
|---|---|
| `banner.svg` | Title and an HSV color disc |
| `conversions.svg` | The formats and the functions that connect them |
| `color_spaces.svg` | `HsvToRgb` and `HslToRgb` swept over hue and saturation / value / lightness |
| `temperature.svg` | `TemperatureToRgb` from 1000 K to 12000 K and its red, green and blue curves |
| `wiring.svg` | RGB LED wiring used by the examples |
