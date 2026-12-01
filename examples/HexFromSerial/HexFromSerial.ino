// HexFromSerial
// Type a web color such as #FF8800, FF8800 or #F80 in the Serial Monitor
// (115200 baud, "Newline" line ending) and the RGB LED shows it.
// The sketch also prints the color as HSV and HSL.
//
// Hardware: same wiring as the RainbowRgbLed example
// (RGB LED + three 220 ohm resistors on three PWM pins).

#include <ColorConverterLib.h>

#if defined(ESP8266)
const uint8_t PIN_RED = 14;   // D5
const uint8_t PIN_GREEN = 12; // D6
const uint8_t PIN_BLUE = 13;  // D7
#elif defined(ESP32)
const uint8_t PIN_RED = 25;
const uint8_t PIN_GREEN = 26;
const uint8_t PIN_BLUE = 27;
#else
const uint8_t PIN_RED = 9;
const uint8_t PIN_GREEN = 10;
const uint8_t PIN_BLUE = 11;
#endif

void setup()
{
	Serial.begin(115200);
#if defined(ESP8266)
	analogWriteRange(255);
#endif
	pinMode(PIN_RED, OUTPUT);
	pinMode(PIN_GREEN, OUTPUT);
	pinMode(PIN_BLUE, OUTPUT);
	Serial.println("Type a hex color, for example #FF8800");
}

void loop()
{
	if (!Serial.available()) return;

	String text = Serial.readStringUntil('\n');
	text.trim();
	if (text.length() == 0) return;

	uint8_t red, green, blue;
	ColorConverter::HexToRgb(text, red, green, blue);

	analogWrite(PIN_RED, red);
	analogWrite(PIN_GREEN, green);
	analogWrite(PIN_BLUE, blue);

	// Print it back in a normalized form, plus HSV and HSL
	String hex;
	ColorConverter::RgbToHex(red, green, blue, hex);

	double hue, saturation, value, lightness;
	ColorConverter::RgbToHsv(red, green, blue, hue, saturation, value);

	Serial.print("#");
	Serial.print(hex);
	Serial.print("  RGB(");
	Serial.print(red);
	Serial.print(", ");
	Serial.print(green);
	Serial.print(", ");
	Serial.print(blue);
	Serial.print(")  HSV(");
	Serial.print(hue * 360, 0);
	Serial.print(", ");
	Serial.print(saturation * 100, 0);
	Serial.print("%, ");
	Serial.print(value * 100, 0);
	Serial.print("%)");

	ColorConverter::RgbToHsl(red, green, blue, hue, saturation, lightness);
	Serial.print("  HSL(");
	Serial.print(hue * 360, 0);
	Serial.print(", ");
	Serial.print(saturation * 100, 0);
	Serial.print("%, ");
	Serial.print(lightness * 100, 0);
	Serial.println("%)");
}
