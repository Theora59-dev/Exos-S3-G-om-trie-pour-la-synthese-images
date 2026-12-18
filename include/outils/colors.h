#pragma once

#include <sys/types.h>
class Color {
  public:
	unsigned char r = 0;
	unsigned char g = 0;
	unsigned char b = 0;
	unsigned char a = 0xFF;
	Color(const ulong color) {
		this->r = (color >> 24) & (0xFF);
		this->g = (color >> 16) & (0xFF);
		this->b = (color >> 8) & (0xFF);
		this->a = color & (0xFF);
	}

	Color(const unsigned char r = 0, const unsigned char g = 0, const unsigned char b = 0,
	      const unsigned char a = 0) {
		this->a = a;
		this->b = b;
		this->g = g;
		this->r = r;
	}

	// 10 couleurs par défaut les plus utilisées.
	static Color black() { return Color(0x000000FFUL); }
	static Color white() { return Color(0xFFFFFFFFUL); }
	static Color red() { return Color(0xFF0000FFUL); }
	static Color green() { return Color(0x00FF00FFUL); }
	static Color blue() { return Color(0x0000FFFFUL); }
	static Color yellow() { return Color(0xFFFF00FFUL); }
	static Color cyan() { return Color(0x00FFFFFFUL); }
	static Color magenta() { return Color(0xFF00FFFFUL); }
	static Color gray() { return Color(0x808080FFUL); }
	static Color orange() { return Color(0xFFA500FFUL); }

	ulong to_rgba() const {
		return ((ulong)this->r << 24) | ((ulong)this->g << 16) | ((ulong)this->b << 8) |
		       (ulong)this->a;
	}

	// Format BGRA : 0xBBGGRR AA.
	ulong to_bgra() const {
		return ((ulong)this->b << 24) | ((ulong)this->g << 16) | ((ulong)this->r << 8) |
		       (ulong)this->a;
	}

	// Alias de to_bgra() (nom demande : to_brga).
	ulong to_brga() const { return this->to_bgra(); }

	static Color interpolate_color(Color color1, Color color2, float t) {
		if (t < 0.0f)
			t = 0.0f;
		if (t > 1.0f)
			t = 1.0f;

		return Color((unsigned char)(color1.r * (1 - t) + color2.r * t),
		             (unsigned char)(color1.g * (1 - t) + color2.g * t),
		             (unsigned char)(color1.b * (1 - t) + color2.b * t),
		             (unsigned char)(color1.a * (1 - t) + color2.a * t));
	}

	static ulong interpolate_color(ulong color1, ulong color2, float t) {
		return interpolate_color(Color(color1), Color(color2), t).to_rgba();
	}
};
