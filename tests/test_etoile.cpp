#include "disque.h"
#include <bmp_image_manager.h>
#include <cmath>
#include <iostream>
#include <matrice_rgba.h>
#include <segment.h>
#include <vecteur_2d.h>

using namespace std;

int main(void) {
	const int WIDTH = 500;
	const int HEIGHT = 500;
	const double PI = 3.14159265358979323846;

	unsigned long matrice[HEIGHT][WIDTH];

	for (int i = 0; i < HEIGHT; ++i)
		for (int j = 0; j < WIDTH; ++j)
			matrice[i][j] = 0x000000FF;

	const double rot = 2 * PI / 5;
	const int star_radius = 200;

	Vecteur2D vertex[10];

	Vecteur2D center = Vecteur2D(WIDTH / 2, HEIGHT / 2);

	for (int i = 0; i < 5; ++i) {
		double theta = -PI / 2 + i * rot;
		Vecteur2D point = center + Vecteur2D::creePolaire(theta) * star_radius;

		int x = (int)round(point.x);
		int y = (int)round(point.y);

		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
			vertex[i * 2] = Vecteur2D(x, y);
			matrice[y][x] = 0xFFFFFFFF;
		}
	}
	int star_second_radius = 0.5 * star_radius;

	for (int i = 0; i < 5; ++i) {
		double theta = -PI / 2 + PI / 5 + i * rot;
		Vecteur2D point = center + Vecteur2D::creePolaire(theta) * star_second_radius;

		int x = (int)round(point.x);
		int y = (int)round(point.y);
		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
			vertex[i * 2 + 1] = Vecteur2D(x, y);
			matrice[y][x] = 0xFF00FFFF;
		}
	}

	for (int i = 0; i < 10; i++) {
		cout << vertex[i] << endl;
		Segment::dessine(vertex[i], vertex[(i + 1) % 10], 5, 0xFFFF00FF, matrice, WIDTH);
	}

	const auto rgba = matriceVersRgba(matrice);
	write_bmp_from_rgba_matrix(rgba.data(), WIDTH, HEIGHT, "cercle.bmp");
}
