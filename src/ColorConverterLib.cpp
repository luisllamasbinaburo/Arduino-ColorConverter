/***************************************************
Copyright (c) 2017 Luis Llamas
(www.luisllamas.es)

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

#include "ColorConverterLib.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

void ColorConverter::RgbToHsv(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &value)
{
	double rd = red / 255.0;
	double gd = green / 255.0;
	double bd = blue / 255.0;
	double max = threeway_max(rd, gd, bd);
	double min = threeway_min(rd, gd, bd);
	double d = max - min;

	value = max;
	saturation = max == 0 ? 0 : d / max;

	hue = 0;
	if (d > 0)
	{
		if (max == rd)      hue = (gd - bd) / d + (gd < bd ? 6 : 0);
		else if (max == gd) hue = (bd - rd) / d + 2;
		else                hue = (rd - gd) / d + 4;
		hue /= 6;
	}
}

void ColorConverter::RgbToHsl(uint8_t red, uint8_t green, uint8_t blue, double &hue, double &saturation, double &lightness)
{
	double rd = red / 255.0;
	double gd = green / 255.0;
	double bd = blue / 255.0;
	double max = threeway_max(rd, gd, bd);
	double min = threeway_min(rd, gd, bd);
	double d = max - min;

	lightness = (max + min) / 2;
	hue = 0;
	saturation = 0;

	if (d > 0)
	{
		saturation = lightness > 0.5 ? d / (2 - max - min) : d / (max + min);
		if (max == rd)      hue = (gd - bd) / d + (gd < bd ? 6 : 0);
		else if (max == gd) hue = (bd - rd) / d + 2;
		else                hue = (rd - gd) / d + 4;
		hue /= 6;
	}
}

void ColorConverter::HsvToRgb(double hue, double saturation, double value, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	hue = wrapHue(hue);
	saturation = clamp01(saturation);
	value = clamp01(value);

	int i = static_cast<int>(hue * 6);
	double f = hue * 6 - i;
	double p = value * (1 - saturation);
	double q = value * (1 - f * saturation);
	double t = value * (1 - (1 - f) * saturation);

	double r, g, b;
	switch (i % 6)
	{
	case 0:  r = value; g = t;     b = p;     break;
	case 1:  r = q;     g = value; b = p;     break;
	case 2:  r = p;     g = value; b = t;     break;
	case 3:  r = p;     g = q;     b = value; break;
	case 4:  r = t;     g = p;     b = value; break;
	default: r = value; g = p;     b = q;     break;
	}

	red = toByte(r);
	green = toByte(g);
	blue = toByte(b);
}

void ColorConverter::HslToRgb(double hue, double saturation, double lightness, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	hue = wrapHue(hue);
	saturation = clamp01(saturation);
	lightness = clamp01(lightness);

	double r, g, b;
	if (saturation == 0)
	{
		r = g = b = lightness; // achromatic (grey)
	}
	else
	{
		double q = lightness < 0.5 ? lightness * (1 + saturation) : lightness + saturation - lightness * saturation;
		double p = 2 * lightness - q;
		r = hue2rgb(p, q, hue + 1 / 3.0);
		g = hue2rgb(p, q, hue);
		b = hue2rgb(p, q, hue - 1 / 3.0);
	}

	red = toByte(r);
	green = toByte(g);
	blue = toByte(b);
}

// Approximation of the black body color by Tanner Helland.
// Valid from 1000 K to 40000 K.
void ColorConverter::TemperatureToRgb(long kelvin, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	long k = kelvin;
	if (k < 1000) k = 1000;
	if (k > 40000L) k = 40000L;
	double temp = k / 100.0;

	double r, g, b;
	if (temp <= 66)
	{
		r = 255;
		g = 99.4708025861 * log(temp) - 161.1195681661;
		b = temp <= 19 ? 0 : 138.5177312231 * log(temp - 10) - 305.0447927307;
	}
	else
	{
		r = 329.698727446 * pow(temp - 60, -0.1332047592);
		g = 288.1221695283 * pow(temp - 60, -0.0755148492);
		b = 255;
	}

	red = toByte(r / 255);
	green = toByte(g / 255);
	blue = toByte(b / 255);
}

void ColorConverter::HexToRgb(const char *hex, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	if (hex == nullptr) hex = "";
	if (hex[0] == '#') hex++;

	unsigned long number = strtoul(hex, nullptr, 16);

	if (strlen(hex) == 3)
	{
		// Short form "RGB" -> "RRGGBB"
		red = ((number >> 8) & 0xF) * 0x11;
		green = ((number >> 4) & 0xF) * 0x11;
		blue = (number & 0xF) * 0x11;
	}
	else
	{
		red = (number >> 16) & 0xFF;
		green = (number >> 8) & 0xFF;
		blue = number & 0xFF;
	}
}

void ColorConverter::HexToRgb(const String &hex, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	HexToRgb(hex.c_str(), red, green, blue);
}

void ColorConverter::RgbToHex(uint8_t red, uint8_t green, uint8_t blue, String &hex)
{
	static const char digits[] = "0123456789ABCDEF";
	char buffer[7];
	buffer[0] = digits[red >> 4];
	buffer[1] = digits[red & 0xF];
	buffer[2] = digits[green >> 4];
	buffer[3] = digits[green & 0xF];
	buffer[4] = digits[blue >> 4];
	buffer[5] = digits[blue & 0xF];
	buffer[6] = '\0';
	hex = buffer;
}

double ColorConverter::threeway_max(double a, double b, double c)
{
	double m = a > b ? a : b;
	return m > c ? m : c;
}

double ColorConverter::threeway_min(double a, double b, double c)
{
	double m = a < b ? a : b;
	return m < c ? m : c;
}

double ColorConverter::hue2rgb(double p, double q, double t)
{
	if (t < 0) t += 1;
	if (t > 1) t -= 1;
	if (t < 1 / 6.0) return p + (q - p) * 6 * t;
	if (t < 1 / 2.0) return q;
	if (t < 2 / 3.0) return p + (q - p) * (2 / 3.0 - t) * 6;
	return p;
}

double ColorConverter::clamp01(double x)
{
	if (x < 0) return 0;
	if (x > 1) return 1;
	return x;
}

double ColorConverter::wrapHue(double hue)
{
	hue -= floor(hue); // 1.25 -> 0.25, -0.25 -> 0.75
	return hue >= 1 ? 0 : hue;
}

uint8_t ColorConverter::toByte(double x)
{
	return static_cast<uint8_t>(clamp01(x) * 255 + 0.5);
}
