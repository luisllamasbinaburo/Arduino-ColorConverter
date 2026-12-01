// Unit tests for ColorConverter. They run on a PC against a minimal Arduino mock.
//   g++ -std=c++11 -I extras/test/mock -I src src/ColorConverterLib.cpp extras/test/tests.cpp -o tests
// or with CMake (see CMakeLists.txt in this folder).

#include "ColorConverterLib.h"
#include <cmath>
#include <cstdio>

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                    \
	do                                                                 \
	{                                                                  \
		checks++;                                                      \
		if (!(cond))                                                   \
		{                                                              \
			failures++;                                                \
			std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); \
		}                                                              \
	} while (0)

static bool near(double a, double b, double eps = 1e-3) { return std::fabs(a - b) < eps; }

static bool rgbEquals(uint8_t r, uint8_t g, uint8_t b, uint8_t er, uint8_t eg, uint8_t eb)
{
	if (r == er && g == eg && b == eb) return true;
	std::printf("     got (%d, %d, %d), expected (%d, %d, %d)\n", r, g, b, er, eg, eb);
	return false;
}

static void testRgbToHsv()
{
	double h, s, v;
	ColorConverter::RgbToHsv(255, 0, 0, h, s, v);
	CHECK(near(h, 0) && near(s, 1) && near(v, 1));
	ColorConverter::RgbToHsv(0, 255, 0, h, s, v);
	CHECK(near(h, 1 / 3.0));
	ColorConverter::RgbToHsv(0, 0, 255, h, s, v);
	CHECK(near(h, 2 / 3.0));
	ColorConverter::RgbToHsv(255, 0, 255, h, s, v);
	CHECK(near(h, 5 / 6.0));
	ColorConverter::RgbToHsv(0, 0, 0, h, s, v);
	CHECK(near(h, 0) && near(s, 0) && near(v, 0));
	ColorConverter::RgbToHsv(128, 128, 128, h, s, v);
	CHECK(near(h, 0) && near(s, 0) && near(v, 128 / 255.0));
}

static void testRgbToHsl()
{
	double h, s, l;
	ColorConverter::RgbToHsl(255, 0, 0, h, s, l);
	CHECK(near(h, 0) && near(s, 1) && near(l, 0.5));
	ColorConverter::RgbToHsl(255, 255, 255, h, s, l);
	CHECK(near(s, 0) && near(l, 1));
	ColorConverter::RgbToHsl(50, 100, 150, h, s, l);
	CHECK(near(h, 210 / 360.0) && near(s, 0.5) && near(l, 100 / 255.0));
}

static void testHsvToRgb()
{
	uint8_t r, g, b;
	ColorConverter::HsvToRgb(0, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 0, 0));
	ColorConverter::HsvToRgb(1 / 6.0, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 255, 0));
	ColorConverter::HsvToRgb(0.5, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 255, 255));
	ColorConverter::HsvToRgb(0, 0, 0.5, r, g, b);
	CHECK(rgbEquals(r, g, b, 128, 128, 128)); // rounded, not truncated to 127

	// Hue wraps around, out of range saturation/value are clamped
	ColorConverter::HsvToRgb(1.0, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 0, 0));
	ColorConverter::HsvToRgb(1.5, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 255, 255));
	ColorConverter::HsvToRgb(-0.5, 1, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 255, 255));
	ColorConverter::HsvToRgb(0, 2, 2, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 0, 0));
}

static void testHslToRgb()
{
	uint8_t r, g, b;
	ColorConverter::HslToRgb(0, 1, 0.5, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 0, 0));
	ColorConverter::HslToRgb(1 / 3.0, 1, 0.5, r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 255, 0));
	ColorConverter::HslToRgb(0, 0, 1, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 255, 255));
	ColorConverter::HslToRgb(0.25, 1, 0, r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 0, 0));
	ColorConverter::HslToRgb(210 / 360.0, 0.5, 100 / 255.0, r, g, b);
	CHECK(rgbEquals(r, g, b, 50, 100, 150));
}

// Every RGB color must survive RGB -> HSV -> RGB and RGB -> HSL -> RGB unchanged.
static void testRoundTrip()
{
	int bad = 0;
	for (int r = 0; r < 256; r += 3)
		for (int g = 0; g < 256; g += 5)
			for (int b = 0; b < 256; b += 7)
			{
				double h, s, x;
				uint8_t r2, g2, b2;
				ColorConverter::RgbToHsv(r, g, b, h, s, x);
				ColorConverter::HsvToRgb(h, s, x, r2, g2, b2);
				if (r2 != r || g2 != g || b2 != b) bad++;
				ColorConverter::RgbToHsl(r, g, b, h, s, x);
				ColorConverter::HslToRgb(h, s, x, r2, g2, b2);
				if (r2 != r || g2 != g || b2 != b) bad++;
			}
	if (bad) std::printf("     %d colors changed after a round trip\n", bad);
	CHECK(bad == 0);
}

static void testTemperature()
{
	uint8_t r, g, b;
	ColorConverter::TemperatureToRgb(1000, r, g, b);
	CHECK(r == 255 && g < 80 && b == 0);
	ColorConverter::TemperatureToRgb(6600, r, g, b);
	CHECK(r == 255 && g == 255); // used to overflow to 0

	// No component may wrap around anywhere in the range
	int prevG = -1;
	bool monotonic = true;
	for (long k = 1000; k <= 6600; k += 100)
	{
		ColorConverter::TemperatureToRgb(k, r, g, b);
		if (g < prevG) monotonic = false;
		prevG = g;
	}
	CHECK(monotonic);

	ColorConverter::TemperatureToRgb(40000L, r, g, b);
	CHECK(b == 255 && r < 170 && r > 140);

	// Out of range values are clamped instead of producing garbage
	uint8_t r2, g2, b2;
	ColorConverter::TemperatureToRgb(0, r, g, b);
	ColorConverter::TemperatureToRgb(1000, r2, g2, b2);
	CHECK(rgbEquals(r, g, b, r2, g2, b2));
	ColorConverter::TemperatureToRgb(-500, r, g, b);
	CHECK(rgbEquals(r, g, b, r2, g2, b2));
	ColorConverter::TemperatureToRgb(100000L, r, g, b);
	ColorConverter::TemperatureToRgb(40000L, r2, g2, b2);
	CHECK(rgbEquals(r, g, b, r2, g2, b2));
}

static void testHex()
{
	uint8_t r, g, b;
	ColorConverter::HexToRgb("#FF8000", r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 128, 0));
	ColorConverter::HexToRgb("010509", r, g, b);
	CHECK(rgbEquals(r, g, b, 1, 5, 9));
	ColorConverter::HexToRgb("#000000", r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 0, 0));
	ColorConverter::HexToRgb("abcdef", r, g, b);
	CHECK(rgbEquals(r, g, b, 0xAB, 0xCD, 0xEF));
	ColorConverter::HexToRgb("#F80", r, g, b);
	CHECK(rgbEquals(r, g, b, 0xFF, 0x88, 0x00));
	ColorConverter::HexToRgb(String("#123456"), r, g, b);
	CHECK(rgbEquals(r, g, b, 0x12, 0x34, 0x56));
	ColorConverter::HexToRgb("", r, g, b);
	CHECK(rgbEquals(r, g, b, 0, 0, 0));

	String hex;
	ColorConverter::RgbToHex(255, 128, 0, hex);
	CHECK(hex == "FF8000");
	ColorConverter::RgbToHex(1, 5, 9, hex);
	CHECK(hex == "010509");
	ColorConverter::RgbToHex(255, 255, 255, hex);
	CHECK(hex == "FFFFFF" && hex.length() == 6);

	ColorConverter::HexToRgb(hex, r, g, b);
	CHECK(rgbEquals(r, g, b, 255, 255, 255));
}

int main()
{
	testRgbToHsv();
	testRgbToHsl();
	testHsvToRgb();
	testHslToRgb();
	testRoundTrip();
	testTemperature();
	testHex();

	std::printf("%d checks, %d failed\n", checks, failures);
	return failures == 0 ? 0 : 1;
}
