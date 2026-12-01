// BasicConversions
// Converts one color between every format and prints the results.
// No extra hardware needed: open the Serial Monitor at 115200 baud.

#include <ColorConverterLib.h>

void printRgb(const char *label, uint8_t red, uint8_t green, uint8_t blue)
{
	Serial.print(label);
	Serial.print(" R:");
	Serial.print(red);
	Serial.print(" G:");
	Serial.print(green);
	Serial.print(" B:");
	Serial.println(blue);
}

void setup()
{
	Serial.begin(115200);
	while (!Serial) {}

	// Starting color: a steel blue
	uint8_t red = 50;
	uint8_t green = 100;
	uint8_t blue = 150;
	printRgb("Original      ", red, green, blue);

	// RGB -> HSV. Hue, saturation and value are returned in the range 0.0 - 1.0
	double hue, saturation, value;
	ColorConverter::RgbToHsv(red, green, blue, hue, saturation, value);
	Serial.print("HSV            H:");
	Serial.print(hue * 360, 1); // multiply by 360 to get degrees
	Serial.print(" S:");
	Serial.print(saturation, 3);
	Serial.print(" V:");
	Serial.println(value, 3);

	// HSV -> RGB gives back the original color
	uint8_t r, g, b;
	ColorConverter::HsvToRgb(hue, saturation, value, r, g, b);
	printRgb("HSV -> RGB    ", r, g, b);

	// RGB -> HSL and back
	double lightness;
	ColorConverter::RgbToHsl(red, green, blue, hue, saturation, lightness);
	Serial.print("HSL            H:");
	Serial.print(hue * 360, 1);
	Serial.print(" S:");
	Serial.print(saturation, 3);
	Serial.print(" L:");
	Serial.println(lightness, 3);

	ColorConverter::HslToRgb(hue, saturation, lightness, r, g, b);
	printRgb("HSL -> RGB    ", r, g, b);

	// RGB -> hex string (without '#')
	String hex;
	ColorConverter::RgbToHex(red, green, blue, hex);
	Serial.print("Hex            ");
	Serial.println(hex);

	// Hex string -> RGB. "#RRGGBB", "RRGGBB", "#RGB" and "RGB" are accepted
	ColorConverter::HexToRgb("#FF8000", r, g, b);
	printRgb("#FF8000       ", r, g, b);

	// Color temperature in kelvin -> RGB (1000 K - 40000 K)
	ColorConverter::TemperatureToRgb(2700, r, g, b);
	printRgb("2700 K (warm) ", r, g, b);
	ColorConverter::TemperatureToRgb(6500, r, g, b);
	printRgb("6500 K (day)  ", r, g, b);
}

void loop()
{
}
