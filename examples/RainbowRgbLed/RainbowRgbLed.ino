// RainbowRgbLed
// Cycles an RGB LED through every hue using HSV.
//
// Hardware: one RGB LED (common cathode) and three 220 ohm resistors.
// Wire each color leg through a resistor to a PWM pin, and the long leg to GND.
// For a common anode LED, connect the long leg to 5V/3.3V and set COMMON_ANODE to true.

#include <ColorConverterLib.h>

// PWM pins for each board. Change them to match your wiring.
#if defined(ESP8266)
const uint8_t PIN_RED = 14;   // D5
const uint8_t PIN_GREEN = 12; // D6
const uint8_t PIN_BLUE = 13;  // D7
#elif defined(ESP32)
const uint8_t PIN_RED = 25;
const uint8_t PIN_GREEN = 26;
const uint8_t PIN_BLUE = 27;
#else
const uint8_t PIN_RED = 9;    // Arduino UNO / Nano: 9, 10 and 11 are PWM pins
const uint8_t PIN_GREEN = 10;
const uint8_t PIN_BLUE = 11;
#endif

const bool COMMON_ANODE = false;

void setColor(uint8_t red, uint8_t green, uint8_t blue)
{
	if (COMMON_ANODE)
	{
		red = 255 - red;
		green = 255 - green;
		blue = 255 - blue;
	}
	analogWrite(PIN_RED, red);
	analogWrite(PIN_GREEN, green);
	analogWrite(PIN_BLUE, blue);
}

void setup()
{
#if defined(ESP8266)
	analogWriteRange(255); // use the same 0 - 255 range as the Arduino UNO
#endif
	pinMode(PIN_RED, OUTPUT);
	pinMode(PIN_GREEN, OUTPUT);
	pinMode(PIN_BLUE, OUTPUT);
}

void loop()
{
	// Hue goes from 0.0 (red) through green and blue back to 1.0 (red again).
	// Saturation 1.0 = vivid color, value 1.0 = full brightness.
	for (int step = 0; step < 360; step++)
	{
		uint8_t red, green, blue;
		ColorConverter::HsvToRgb(step / 360.0, 1.0, 1.0, red, green, blue);
		setColor(red, green, blue);
		delay(20);
	}
}
