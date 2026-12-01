// Generates the SVG images of the README with the real ColorConverter library.
// Every color you see in docs/images was computed by the functions in src/.
//
//   cmake -S tools/generator -B build/generator
//   cmake --build build/generator --config Release
//   build/generator/Release/generator docs/images     (Windows)
//   build/generator/generator docs/images             (Linux / macOS)

#include "ColorConverterLib.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <string>

static const double PI = 3.14159265358979323846;

static const char *FONT = "'Segoe UI', Roboto, Helvetica, Arial, sans-serif";
static const char *MONO = "Consolas, 'Courier New', monospace";

// Palette of the dark card used by every image (readable on light and dark GitHub themes)
static const char *BG0 = "#0b1220";
static const char *BG1 = "#16243d";
static const char *TEXT = "#f8fafc";
static const char *TEXT2 = "#cbd5e1";
static const char *MUTED = "#94a3b8";
static const char *FAINT = "#64748b";

static std::string Fmt(const char *fmt, ...)
{
	va_list args, copy;
	va_start(args, fmt);
	va_copy(copy, args);
	int n = std::vsnprintf(nullptr, 0, fmt, args);
	va_end(args);
	std::string out(n > 0 ? n : 0, '\0');
	std::vsnprintf(&out[0], out.size() + 1, fmt, copy);
	va_end(copy);
	return out;
}

static std::string Hex(uint8_t r, uint8_t g, uint8_t b)
{
	String hex;
	ColorConverter::RgbToHex(r, g, b, hex);
	return std::string("#") + hex.c_str();
}

static std::string Hsv(double h, double s, double v)
{
	uint8_t r, g, b;
	ColorConverter::HsvToRgb(h, s, v, r, g, b);
	return Hex(r, g, b);
}

static std::string Hsl(double h, double s, double l)
{
	uint8_t r, g, b;
	ColorConverter::HslToRgb(h, s, l, r, g, b);
	return Hex(r, g, b);
}

static std::string Kelvin(long k)
{
	uint8_t r, g, b;
	ColorConverter::TemperatureToRgb(k, r, g, b);
	return Hex(r, g, b);
}

static std::string Header(int w, int h)
{
	std::string s = Fmt("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\" font-family=\"%s\">\n", w, h, w, h, FONT);
	s += "  <defs>\n";
	s += Fmt("    <linearGradient id=\"bg\" x1=\"0\" y1=\"0\" x2=\"1\" y2=\"1\"><stop offset=\"0\" stop-color=\"%s\"/><stop offset=\"1\" stop-color=\"%s\"/></linearGradient>\n", BG0, BG1);
	s += "    <marker id=\"arrow\" viewBox=\"0 0 10 10\" refX=\"9\" refY=\"5\" markerWidth=\"7\" markerHeight=\"7\" orient=\"auto-start-reverse\"><path d=\"M0 0L10 5L0 10z\" fill=\"#64748b\"/></marker>\n";
	s += "  </defs>\n";
	s += Fmt("  <rect width=\"%d\" height=\"%d\" rx=\"18\" fill=\"url(#bg)\"/>\n", w, h);
	return s;
}

static bool Save(const std::string &dir, const char *name, const std::string &svg)
{
	std::string path = dir + "/" + name;
	FILE *f = std::fopen(path.c_str(), "wb");
	if (!f)
	{
		std::printf("Cannot write %s\n", path.c_str());
		return false;
	}
	std::fwrite(svg.data(), 1, svg.size(), f);
	std::fclose(f);
	std::printf("%-20s %6zu bytes\n", name, svg.size());
	return true;
}

// Annular sector between radii r0 < r1 and angles a0 < a1 (radians), centered at (cx, cy)
static std::string Sector(double cx, double cy, double r0, double r1, double a0, double a1, const std::string &color)
{
	double x0 = cx + r1 * std::cos(a0), y0 = cy + r1 * std::sin(a0);
	double x1 = cx + r1 * std::cos(a1), y1 = cy + r1 * std::sin(a1);
	double x2 = cx + r0 * std::cos(a1), y2 = cy + r0 * std::sin(a1);
	double x3 = cx + r0 * std::cos(a0), y3 = cy + r0 * std::sin(a0);
	return Fmt("    <path d=\"M%.1f %.1fA%.1f %.1f 0 0 1 %.1f %.1fL%.1f %.1fA%.1f %.1f 0 0 0 %.1f %.1fZ\" fill=\"%s\" stroke=\"%s\" stroke-width=\"0.6\"/>\n",
	           x0, y0, r1, r1, x1, y1, x2, y2, r0, r0, x3, y3, color.c_str(), color.c_str());
}

// ---------------------------------------------------------------- banner

static std::string Banner()
{
	const int W = 1280, H = 340;
	std::string s = Header(W, H);

	// Gradient for the word "Converter", sampled from HsvToRgb
	s += "  <defs><linearGradient id=\"title\" x1=\"0\" y1=\"0\" x2=\"1\" y2=\"0\">";
	for (int i = 0; i <= 6; i++)
		s += Fmt("<stop offset=\"%.3f\" stop-color=\"%s\"/>", i / 6.0, Hsv(0.55 + i * 0.07, 0.75, 1.0).c_str());
	s += "</linearGradient></defs>\n";

	s += Fmt("  <text x=\"64\" y=\"118\" font-size=\"62\" font-weight=\"700\" fill=\"%s\">Color<tspan fill=\"url(#title)\">Converter</tspan></text>\n", TEXT);
	s += Fmt("  <text x=\"66\" y=\"164\" font-size=\"23\" fill=\"%s\">Convert colors on Arduino, ESP8266 and ESP32.</text>\n", TEXT2);
	s += Fmt("  <text x=\"66\" y=\"196\" font-size=\"23\" fill=\"%s\">RGB, HSV, HSL, hex strings and color temperature.</text>\n", MUTED);

	// Format chips
	const char *chips[] = {"RGB", "HSV", "HSL", "HEX", "KELVIN"};
	double x = 66;
	for (int i = 0; i < 5; i++)
	{
		double w = 14 + 11.5 * std::string(chips[i]).size();
		s += Fmt("  <rect x=\"%.0f\" y=\"222\" width=\"%.0f\" height=\"28\" rx=\"14\" fill=\"none\" stroke=\"%s\" stroke-width=\"1.5\"/>\n",
		         x, w, Hsv(0.55 + i * 0.1, 0.6, 1.0).c_str());
		s += Fmt("  <text x=\"%.0f\" y=\"241\" font-size=\"14\" font-weight=\"600\" text-anchor=\"middle\" fill=\"%s\">%s</text>\n", x + w / 2, TEXT2, chips[i]);
		x += w + 10;
	}
	s += Fmt("  <text x=\"66\" y=\"292\" font-size=\"17\" fill=\"%s\" font-family=\"%s\">ColorConverter::HsvToRgb(hue, saturation, value, r, g, b);</text>\n", FAINT, MONO);

	// HSV color disc: hue around the circle, saturation from the center outwards
	const double cx = 1060, cy = 170, R = 135;
	const int RINGS = 7, SEGMENTS = 72;
	s += "  <g>\n";
	for (int ring = 0; ring < RINGS; ring++)
	{
		double r0 = R * ring / RINGS, r1 = R * (ring + 1) / RINGS;
		double sat = (ring + 1.0) / RINGS;
		for (int seg = 0; seg < SEGMENTS; seg++)
		{
			double hue = (seg + 0.5) / SEGMENTS;
			double a0 = 2 * PI * seg / SEGMENTS - PI / 2, a1 = 2 * PI * (seg + 1) / SEGMENTS - PI / 2;
			s += Sector(cx, cy, r0, r1, a0, a1, Hsv(hue, sat, 1.0));
		}
	}
	s += "  </g>\n";
	s += Fmt("  <circle cx=\"%.0f\" cy=\"%.0f\" r=\"%.0f\" fill=\"none\" stroke=\"%s\" stroke-width=\"6\"/>\n", cx, cy, R + 3, BG1);
	s += "</svg>\n";
	return s;
}

// ---------------------------------------------------------------- HSV / HSL grids

static std::string ColorSpaces()
{
	const int W = 1350, H = 400;
	const int COLS = 36, ROWS = 11, CW = 10, CH = 20;
	const int top = 82;
	std::string s = Header(W, H);

	struct Panel
	{
		const char *title;
		const char *axis;
		int mode; // 0 = HSV saturation, 1 = HSV value, 2 = HSL lightness
	} panels[] = {
	    {"HsvToRgb(hue, saturation, 1.0)", "saturation", 0},
	    {"HsvToRgb(hue, 1.0, value)", "value", 1},
	    {"HslToRgb(hue, 1.0, lightness)", "lightness", 2},
	};

	for (int p = 0; p < 3; p++)
	{
		int x0 = 100 + p * 435;
		s += Fmt("  <text x=\"%d\" y=\"52\" font-size=\"17\" fill=\"%s\" font-family=\"%s\">%s</text>\n", x0, TEXT, MONO, panels[p].title);

		for (int row = 0; row < ROWS; row++)
		{
			double y = 1.0 - row / double(ROWS - 1); // 1.0 at the top, 0.0 at the bottom
			for (int col = 0; col < COLS; col++)
			{
				double hue = col / double(COLS);
				std::string c = panels[p].mode == 0 ? Hsv(hue, y, 1.0) : panels[p].mode == 1 ? Hsv(hue, 1.0, y) : Hsl(hue, 1.0, y);
				s += Fmt("  <rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x0 + col * CW, top + row * CH, CW - 1, CH - 1, c.c_str());
			}
		}

		// Axes
		for (int i = 0; i <= 2; i++)
			s += Fmt("  <text x=\"%d\" y=\"%d\" font-size=\"13\" text-anchor=\"end\" fill=\"%s\">%.1f</text>\n",
			         x0 - 8, top + i * (ROWS - 1) * CH / 2 + CH / 2 + 4, MUTED, 1.0 - i * 0.5);
		s += Fmt("  <text x=\"%d\" y=\"%d\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\" transform=\"rotate(-90 %d %d)\">%s</text>\n",
		         x0 - 44, top + ROWS * CH / 2, MUTED, x0 - 44, top + ROWS * CH / 2, panels[p].axis);
		int yAxis = top + ROWS * CH + 20;
		for (int i = 0; i <= 4; i++)
			s += Fmt("  <text x=\"%d\" y=\"%d\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">%.2g</text>\n",
			         x0 + i * COLS * CW / 4, yAxis, MUTED, i * 0.25);
		s += Fmt("  <text x=\"%d\" y=\"%d\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">hue  (0.0 = 0°, 1.0 = 360°)</text>\n",
		         x0 + COLS * CW / 2, yAxis + 24, FAINT);
	}
	s += "</svg>\n";
	return s;
}

// ---------------------------------------------------------------- color temperature

static std::string Temperature()
{
	const int W = 1280, H = 560;
	const double K0 = 1000, K1 = 12000;
	const double x0 = 90, x1 = 1220;
	auto X = [&](double k) { return x0 + (k - K0) / (K1 - K0) * (x1 - x0); };

	std::string s = Header(W, H);
	s += Fmt("  <text x=\"%.0f\" y=\"46\" font-size=\"17\" fill=\"%s\" font-family=\"%s\">TemperatureToRgb(kelvin, r, g, b)</text>\n", x0, TEXT, MONO);

	// Reference light sources
	struct Mark
	{
		long k;
		const char *label;
	} marks[] = {{1900, "candle"}, {2700, "warm bulb"}, {4000, "cool white"}, {6500, "daylight"}, {10000, "blue sky"}};
	for (const Mark &m : marks)
	{
		s += Fmt("  <text x=\"%.1f\" y=\"84\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">%s</text>\n", X(m.k), TEXT2, m.label);
		s += Fmt("  <line x1=\"%.1f\" y1=\"90\" x2=\"%.1f\" y2=\"98\" stroke=\"%s\" stroke-width=\"1.5\"/>\n", X(m.k), X(m.k), MUTED);
	}

	// Color bar, one swatch every 100 K
	const double barTop = 100, barH = 70;
	double step = (x1 - x0) / ((K1 - K0) / 100);
	for (long k = 1000; k < 12000; k += 100)
		s += Fmt("  <rect x=\"%.1f\" y=\"%.0f\" width=\"%.1f\" height=\"%.0f\" fill=\"%s\"/>\n", X(k), barTop, step + 0.4, barH, Kelvin(k + 50).c_str());

	// Chart of the three channels
	const double cTop = 230, cBottom = 490;
	auto Y = [&](double v) { return cBottom - v / 255 * (cBottom - cTop); };

	for (int k = 1000; k <= 12000; k += 1000)
	{
		s += Fmt("  <line x1=\"%.1f\" y1=\"%.0f\" x2=\"%.1f\" y2=\"%.0f\" stroke=\"#ffffff\" stroke-opacity=\"0.06\"/>\n", X(k), cTop, X(k), cBottom);
		s += Fmt("  <text x=\"%.1f\" y=\"%.0f\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">%d</text>\n", X(k), barTop + barH + 22, MUTED, k);
	}
	for (int v = 0; v <= 255; v += 64)
	{
		int value = v == 256 ? 255 : v;
		s += Fmt("  <line x1=\"%.0f\" y1=\"%.1f\" x2=\"%.0f\" y2=\"%.1f\" stroke=\"#ffffff\" stroke-opacity=\"0.08\"/>\n", x0, Y(value), x1, Y(value));
		s += Fmt("  <text x=\"%.0f\" y=\"%.1f\" font-size=\"13\" text-anchor=\"end\" fill=\"%s\">%d</text>\n", x0 - 10, Y(value) + 4, MUTED, value);
	}
	s += Fmt("  <line x1=\"%.0f\" y1=\"%.1f\" x2=\"%.0f\" y2=\"%.1f\" stroke=\"#ffffff\" stroke-opacity=\"0.08\"/>\n", x0, Y(255), x1, Y(255));
	s += Fmt("  <text x=\"%.0f\" y=\"%.1f\" font-size=\"13\" text-anchor=\"end\" fill=\"%s\">255</text>\n", x0 - 10, Y(255) + 4, MUTED);
	s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">kelvin</text>\n", (x0 + x1) / 2, cBottom + 40, FAINT);

	const char *colors[] = {"#ef4444", "#22c55e", "#3b82f6"};
	const char *names[] = {"red", "green", "blue"};
	for (int ch = 0; ch < 3; ch++)
	{
		std::string pts;
		for (long k = 1000; k <= 12000; k += 50)
		{
			uint8_t c[3];
			ColorConverter::TemperatureToRgb(k, c[0], c[1], c[2]);
			pts += Fmt("%.1f,%.1f ", X(k), Y(c[ch]));
		}
		s += Fmt("  <polyline points=\"%s\" fill=\"none\" stroke=\"%s\" stroke-width=\"3\" stroke-linejoin=\"round\"/>\n", pts.c_str(), colors[ch]);
		s += Fmt("  <rect x=\"%.0f\" y=\"%.0f\" width=\"14\" height=\"4\" rx=\"2\" fill=\"%s\"/>\n", x1 - 250 + ch * 85, cBottom + 31, colors[ch]);
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"13\" fill=\"%s\">%s</text>\n", x1 - 230 + ch * 85, cBottom + 37, MUTED, names[ch]);
	}
	s += "</svg>\n";
	return s;
}

// ---------------------------------------------------------------- conversions diagram

struct Node
{
	double x, y;          // center
	const char *title;
	std::string line1, line2;
	std::string swatch;
};

static const double NW = 270, NH = 116;

// Point where the segment from 'from' to the center of 'to' leaves the box of 'to', with a gap
static void Edge(const Node &from, const Node &to, double gap, double &ex, double &ey)
{
	double dx = from.x - to.x, dy = from.y - to.y;
	double t = std::fmin(NW / 2 / std::fabs(dx), NH / 2 / std::fabs(dy));
	double len = std::sqrt(dx * dx + dy * dy);
	ex = to.x + dx * t + dx / len * gap;
	ey = to.y + dy * t + dy / len * gap;
}

static std::string Conversions()
{
	const int W = 1280, H = 440;
	std::string s = Header(W, H);

	const uint8_t r = 50, g = 100, b = 150;
	double h, sat, v, l;
	char buf[128];

	Node rgb = {640, 220, "RGB", "", "uint8_t  0 ... 255", Hex(r, g, b)};
	std::snprintf(buf, sizeof(buf), "%d, %d, %d", r, g, b);
	rgb.line1 = buf;

	ColorConverter::RgbToHsv(r, g, b, h, sat, v);
	std::snprintf(buf, sizeof(buf), "%.3f, %.3f, %.3f", h, sat, v);
	Node hsv = {190, 100, "HSV", buf, "double  0.0 ... 1.0", Hsv(h, sat, v)};

	ColorConverter::RgbToHsl(r, g, b, h, sat, l);
	std::snprintf(buf, sizeof(buf), "%.3f, %.3f, %.3f", h, sat, l);
	Node hsl = {190, 340, "HSL", buf, "double  0.0 ... 1.0", Hsl(h, sat, l)};

	String hexText;
	ColorConverter::RgbToHex(r, g, b, hexText);
	std::snprintf(buf, sizeof(buf), "\"%s\"", hexText.c_str());
	uint8_t hr, hg, hb;
	ColorConverter::HexToRgb(hexText, hr, hg, hb);
	Node hex = {1090, 100, "HEX", buf, "\"#RRGGBB\"  \"#RGB\"", Hex(hr, hg, hb)};

	Node kelvin = {1090, 340, "KELVIN", "2700", "1000 ... 40000 K", Kelvin(2700)};

	struct Link
	{
		const Node *other;
		const char *to;   // from RGB to the other format
		const char *from; // from the other format to RGB
	} links[] = {
	    {&hsv, "RgbToHsv", "HsvToRgb"},
	    {&hsl, "RgbToHsl", "HslToRgb"},
	    {&hex, "RgbToHex", "HexToRgb"},
	    {&kelvin, nullptr, "TemperatureToRgb"},
	};

	for (const Link &link : links)
	{
		double ax, ay, bx, by;
		Edge(*link.other, rgb, 6, ax, ay);
		Edge(rgb, *link.other, 6, bx, by);
		if (link.to)
			s += Fmt("  <line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"%s\" stroke-width=\"2.5\" marker-start=\"url(#arrow)\" marker-end=\"url(#arrow)\"/>\n", ax, ay, bx, by, FAINT);
		else
			s += Fmt("  <line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"%s\" stroke-width=\"2.5\" marker-start=\"url(#arrow)\"/>\n", ax, ay, bx, by, FAINT);

		// Label pill at the middle of the line
		double mx = (ax + bx) / 2, my = (ay + by) / 2;
		double pw = 190, ph = link.to ? 50 : 30;
		s += Fmt("  <rect x=\"%.1f\" y=\"%.1f\" width=\"%.0f\" height=\"%.0f\" rx=\"10\" fill=\"%s\" stroke=\"#334155\"/>\n", mx - pw / 2, my - ph / 2, pw, ph, BG0);
		if (link.to)
		{
			s += Fmt("  <text x=\"%.1f\" y=\"%.1f\" font-size=\"14\" text-anchor=\"middle\" fill=\"%s\" font-family=\"%s\">%s()</text>\n", mx, my - 5, TEXT2, MONO, link.to);
			s += Fmt("  <text x=\"%.1f\" y=\"%.1f\" font-size=\"14\" text-anchor=\"middle\" fill=\"%s\" font-family=\"%s\">%s()</text>\n", mx, my + 16, TEXT2, MONO, link.from);
		}
		else
		{
			s += Fmt("  <text x=\"%.1f\" y=\"%.1f\" font-size=\"14\" text-anchor=\"middle\" fill=\"%s\" font-family=\"%s\">%s()</text>\n", mx, my + 5, TEXT2, MONO, link.from);
		}
	}

	const Node *nodes[] = {&rgb, &hsv, &hsl, &hex, &kelvin};
	for (const Node *n : nodes)
	{
		double x = n->x - NW / 2, y = n->y - NH / 2;
		bool main = n == &rgb;
		s += Fmt("  <rect x=\"%.0f\" y=\"%.0f\" width=\"%.0f\" height=\"%.0f\" rx=\"14\" fill=\"#111c30\" stroke=\"%s\" stroke-width=\"%s\"/>\n",
		         x, y, NW, NH, main ? "#60a5fa" : "#334155", main ? "2.5" : "1.5");
		s += Fmt("  <rect x=\"%.0f\" y=\"%.0f\" width=\"56\" height=\"56\" rx=\"10\" fill=\"%s\" stroke=\"#ffffff\" stroke-opacity=\"0.15\"/>\n", x + 18, y + 30, n->swatch.c_str());
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"20\" font-weight=\"700\" fill=\"%s\">%s</text>\n", x + 90, y + 40, TEXT, n->title);
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"15\" fill=\"%s\" font-family=\"%s\">%s</text>\n", x + 90, y + 68, TEXT2, MONO, n->line1.c_str());
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"13\" fill=\"%s\">%s</text>\n", x + 90, y + 92, MUTED, n->line2.c_str());
	}
	s += "</svg>\n";
	return s;
}

// ---------------------------------------------------------------- wiring

static std::string Wiring()
{
	const int W = 1100, H = 380;
	std::string s = Header(W, H);

	// Board
	s += "  <rect x=\"50\" y=\"50\" width=\"300\" height=\"280\" rx=\"16\" fill=\"#0e7490\" stroke=\"#22d3ee\" stroke-opacity=\"0.35\" stroke-width=\"2\"/>\n";
	s += Fmt("  <text x=\"90\" y=\"180\" font-size=\"26\" font-weight=\"700\" fill=\"%s\">Arduino UNO</text>\n", TEXT);
	s += "  <text x=\"90\" y=\"208\" font-size=\"15\" fill=\"#cffafe\">or Nano, ESP8266, ESP32</text>\n";
	s += "  <text x=\"90\" y=\"232\" font-size=\"15\" fill=\"#cffafe\">(see the pin table)</text>\n";

	struct Wire
	{
		const char *pin;
		const char *leg;
		const char *color;
		double y;
		bool resistor;
	} wires[] = {
	    {"~9", "R", "#ef4444", 100, true},
	    {"~10", "G", "#22c55e", 160, true},
	    {"~11", "B", "#3b82f6", 220, true},
	    {"GND", "\xE2\x88\x92  long leg", "#94a3b8", 290, false},
	};

	const double pinX = 350, legX = 790;
	double bodyY[] = {170, 190, 210, 230};
	for (int i = 0; i < 4; i++)
	{
		const Wire &w = wires[i];
		// Pin pad and label
		s += Fmt("  <rect x=\"%.0f\" y=\"%.0f\" width=\"14\" height=\"14\" rx=\"3\" fill=\"#1f2937\" stroke=\"#e2e8f0\" stroke-width=\"1.5\"/>\n", pinX - 7, w.y - 7);
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"16\" font-weight=\"600\" text-anchor=\"end\" fill=\"%s\" font-family=\"%s\">%s</text>\n", pinX - 16, w.y + 5, TEXT, MONO, w.pin);

		if (w.resistor)
		{
			s += Fmt("  <line x1=\"%.0f\" y1=\"%.0f\" x2=\"510\" y2=\"%.0f\" stroke=\"%s\" stroke-width=\"4\" stroke-linecap=\"round\"/>\n", pinX + 7, w.y, w.y, w.color);
			// Resistor
			s += Fmt("  <rect x=\"510\" y=\"%.0f\" width=\"90\" height=\"24\" rx=\"8\" fill=\"#d6b98c\"/>\n", w.y - 12);
			const char *bands[] = {"#dc2626", "#dc2626", "#7c2d12", "#ca8a04"}; // 220 ohm: red red brown gold
			for (int bnd = 0; bnd < 4; bnd++)
				s += Fmt("  <rect x=\"%d\" y=\"%.0f\" width=\"7\" height=\"24\" fill=\"%s\"/>\n", 524 + bnd * 15 + (bnd == 3 ? 12 : 0), w.y - 12, bands[bnd]);
			s += Fmt("  <text x=\"555\" y=\"%.0f\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">220 \xCE\xA9</text>\n", w.y - 20, MUTED);
			s += Fmt("  <line x1=\"600\" y1=\"%.0f\" x2=\"%.0f\" y2=\"%.0f\" stroke=\"%s\" stroke-width=\"4\" stroke-linecap=\"round\"/>\n", w.y, legX, w.y, w.color);
		}
		else
		{
			s += Fmt("  <line x1=\"%.0f\" y1=\"%.0f\" x2=\"%.0f\" y2=\"%.0f\" stroke=\"%s\" stroke-width=\"4\" stroke-linecap=\"round\"/>\n", pinX + 7, w.y, legX, w.y, w.color);
		}

		// Leg of the LED (metal) from the end of the wire into the LED body
		s += Fmt("  <polyline points=\"%.0f,%.0f 840,%.0f 900,%.0f\" fill=\"none\" stroke=\"#cbd5e1\" stroke-width=\"%s\" stroke-linejoin=\"round\"/>\n",
		         legX, w.y, w.y, bodyY[i], i == 3 ? "4" : "3");
		s += Fmt("  <text x=\"%.0f\" y=\"%.0f\" font-size=\"14\" font-weight=\"600\" fill=\"%s\">%s</text>\n", legX + 4, i == 3 ? w.y + 24 : w.y - 10, TEXT2, w.leg);
	}

	// LED body (dome pointing right), glowing in a color computed by the library
	s += Fmt("  <defs><radialGradient id=\"glow\" cx=\"0.4\" cy=\"0.5\" r=\"0.7\"><stop offset=\"0\" stop-color=\"#ffffff\" stop-opacity=\"0.95\"/><stop offset=\"0.45\" stop-color=\"%s\" stop-opacity=\"0.9\"/><stop offset=\"1\" stop-color=\"%s\" stop-opacity=\"0.35\"/></radialGradient></defs>\n",
	         Hsv(0.8, 0.6, 1.0).c_str(), Hsv(0.8, 1.0, 1.0).c_str());
	s += "  <path d=\"M900 140 H960 A60 60 0 0 1 960 260 H900 Z\" fill=\"url(#glow)\" stroke=\"#ffffff\" stroke-opacity=\"0.5\" stroke-width=\"2\"/>\n";
	s += "  <rect x=\"892\" y=\"132\" width=\"10\" height=\"136\" rx=\"3\" fill=\"#e2e8f0\" fill-opacity=\"0.8\"/>\n";
	s += Fmt("  <text x=\"945\" y=\"300\" font-size=\"15\" text-anchor=\"middle\" fill=\"%s\">RGB LED</text>\n", TEXT2);
	s += Fmt("  <text x=\"945\" y=\"320\" font-size=\"13\" text-anchor=\"middle\" fill=\"%s\">common cathode</text>\n", MUTED);
	s += "</svg>\n";
	return s;
}

int main(int argc, char **argv)
{
	std::string dir = argc > 1 ? argv[1] : ".";
	bool ok = true;
	ok &= Save(dir, "banner.svg", Banner());
	ok &= Save(dir, "conversions.svg", Conversions());
	ok &= Save(dir, "color_spaces.svg", ColorSpaces());
	ok &= Save(dir, "temperature.svg", Temperature());
	ok &= Save(dir, "wiring.svg", Wiring());
	return ok ? 0 : 1;
}
