#pragma once

#include "outils/colors.h"
#include "outils/type.h"
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <sys/types.h>
#include <vector>

using namespace std;

class Canvas {
  private:
	ulong *matrix;
	i32 width = 0;
	i32 height = 0;

  public:
	Canvas(int width, int height, Color base_color = Color::black()) {
		this->width = width;
		this->height = height;
		this->matrix = (ulong *)malloc(width * height * sizeof(ulong));
		assert(this->matrix);
		for (i32 x = 0; x < width; x++)
			for (i32 y = 0; y < height; y++)
				this->set_pixel(x, y, base_color);
	}

	~Canvas() { free(matrix); }

	void set_pixel(i32 x, i32 y, Color color) {
		x = abs(x % width);
		y = abs(y % height);
		matrix[y * width + x] = color.to_rgba();
	}
	ulong get_pixel(i32 x, i32 y) {
		x = abs(x % width);
		y = abs(y % height);
		return matrix[y * width + x];
	}

	vector<u8> to_rgba() {
		vector<u8> rgba(this->get_width() * this->get_height() * 4);

		for (size_t i = 0; i < this->get_height(); ++i)
			for (size_t j = 0; j < this->get_width(); ++j) {
				const uint32_t pixel = static_cast<uint32_t>(this->get_pixel(j, i));
				const size_t k = (i * this->get_width() + j) * 4;

				rgba[k + 0] = (pixel >> 24) & 0xFF; // R
				rgba[k + 1] = (pixel >> 16) & 0xFF; // G
				rgba[k + 2] = (pixel >> 8) & 0xFF;  // B
				rgba[k + 3] = pixel & 0xFF;         // A
			}

		return rgba;
	}
	ulong *get_canvas() { return matrix; }
	i32 get_width() { return width; }
	i32 get_height() { return height; }
};
