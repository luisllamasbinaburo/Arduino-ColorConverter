/***************************************************
Copyright (c) 2017 Luis Llamas
(www.luisllamas.es)

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

#ifndef COLOR_CONVERTER_LIB_H
#define COLOR_CONVERTER_LIB_H

#include <Arduino.h>

// Static color conversion functions. No object is needed:
//   ColorConverter::RgbToHsv(r, g, b, h, s, v);
//
// Ranges:
//   red, green, blue                 0 ... 255
//   hue, saturation, value/lightness 0.0 ... 1.0  (hue 0.5 = 180 degrees)
//   kelvin                           1000 ... 40000 (values outside are clamped)
//   hex                              "RRGGBB", "#RRGGBB", "RGB" or "#RGB"
class ColorConverter
{
public:
	static void RgbToHsv(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &value);

	static void RgbToHsl(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &lightness);

	static void HsvToRgb(double hue, double saturation, double value, uint8_t &red, uint8_t &green, uint8_t &blue);

	static void HslToRgb(double hue, double saturation, double lightness, uint8_t &red, uint8_t &green, uint8_t &blue);

	// kelvin is a long so values above 32767 K also work on 8-bit boards (16-bit int)
	static void TemperatureToRgb(long kelvin, uint8_t &red, uint8_t &green, uint8_t &blue);

	static void HexToRgb(const char *hex, uint8_t &red, uint8_t &green, uint8_t &blue);

	static void HexToRgb(const String &hex, uint8_t &red, uint8_t &green, uint8_t &blue);

	static void RgbToHex(uint8_t red, uint8_t green, uint8_t blue, String &hex);

private:
	static double threeway_max(double a, double b, double c);
	static double threeway_min(double a, double b, double c);
	static double hue2rgb(double p, double q, double t);
	static double clamp01(double x);
	static double wrapHue(double hue);
	static uint8_t toByte(double x);
};

#endif
