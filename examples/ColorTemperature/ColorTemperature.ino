// ColorTemperature
// Fades an RGB LED from candle light (1500 K) to cold daylight (12000 K) and back,
// printing each temperature and its RGB value.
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

const long MIN_KELVIN = 1500;
const long MAX_KELVIN = 12000;
const long STEP_KELVIN = 100;

void showTemperature(long kelvin)
{
	uint8_t red, green, blue;
	ColorConverter::TemperatureToRgb(kelvin, red, green, blue);

	analogWrite(PIN_RED, red);
	analogWrite(PIN_GREEN, green);
	analogWrite(PIN_BLUE, blue);

	Serial.print(kelvin);
	Serial.print(" K -> R:");
	Serial.print(red);
	Serial.print(" G:");
	Serial.print(green);
	Serial.print(" B:");
	Serial.println(blue);
	delay(50);
}

void setup()
{
	Serial.begin(115200);
#if defined(ESP8266)
	analogWriteRange(255);
#endif
	pinMode(PIN_RED, OUTPUT);
	pinMode(PIN_GREEN, OUTPUT);
	pinMode(PIN_BLUE, OUTPUT);
}

void loop()
{
	for (long k = MIN_KELVIN; k <= MAX_KELVIN; k += STEP_KELVIN) showTemperature(k);
	for (long k = MAX_KELVIN; k >= MIN_KELVIN; k -= STEP_KELVIN) showTemperature(k);
}
