#include <bmp_image_manager.h>
#include <dessin/disque.h>
#include <dessin/segment.h>
#include <iostream>
#include <matrice_rgba.h>
#include <outils/utils.h>
#include <outils/vecteur_2d.h>

using namespace std;

int main(void) {
	const int WIDTH = 500;
	const int HEIGHT = 500;
	const double PI = 3.14159265358979323846;

	unsigned long matrice[HEIGHT][WIDTH];

	for (int i = 0; i < HEIGHT; ++i)
		for (int j = 0; j < WIDTH; ++j)
			matrice[i][j] = 0x000000FF;

	const int nb_sommet = 5;
	const double rot = 2 * PI / nb_sommet;
	const int star_radius = 200;
	const int nb_point = 2 * nb_sommet;
	Vecteur2D vertex[nb_point];

	Vecteur2D center = Vecteur2D(WIDTH * 0.5, HEIGHT * 0.5);
	int star_second_radius = 0.5 * star_radius;

	Vecteur2D dir_int = Vecteur2D::creePolaire(-PI / 2 + PI / nb_sommet);
	const Vecteur2D step = Vecteur2D::creePolaire(rot);
	const Vecteur2D demi_step = Vecteur2D::creePolaire(-rot / 2);

	for (int i = 0; i < nb_sommet; ++i) {
		Vecteur2D point = center + dir_int * star_radius; // On ne touche plus à rien
		dir_int = dir_int ^ step;                         // On ne touche plus à rien

		int x = (int)point.x;
		int y = (int)point.y;

		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
			vertex[i * 2] = Vecteur2D(x, y);
			matrice[y][x] = 0xFFFFFFFF;
		}
		// Points externes
		point = center + (dir_int ^ demi_step) * star_second_radius;

		x = (int)(point.x);
		y = (int)(point.y);

		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
			vertex[i * 2 + 1] = Vecteur2D(x, y);
			matrice[y][x] = 0xFF00FFFF;
		}
	}

	Vecteur2D tableau_segments[nb_point][2];

	for (int i = 0; i < nb_point; i++) {
		cout << vertex[i] << endl;
		tableau_segments[i][0] = vertex[i];
		tableau_segments[i][1] = vertex[(i + 1) % nb_point];
	}

	// Remplissage de l'étoile
	double angleCapable;
	for (int x = 0; x < WIDTH; x++) {
		for (int y = 0; y < HEIGHT; y++) {
			for (int i = 0; i < nb_point; i++) {
				angleCapable = Utils::angleCapable(Vecteur2D(x, y), vertex, nb_point - 1);
				if (angleCapable >= 2 * PI - Utils::epsilon ||
				    angleCapable <= -2 * PI + Utils::epsilon) {
					Disque::dessine(Vecteur2D(x, y), 1, 0xFFFF00FF, matrice, WIDTH);
				} else {
					Disque::dessine(Vecteur2D(x, y), 1, 0xAA0000FF, matrice, WIDTH);
				}
			}
		}
	}

	// Contour de l'étoile
	for (int i = 0; i < nb_point; i++) {
		Segment::dessine(tableau_segments[i][0], tableau_segments[i][1], 5, 0xFFFF00FF, matrice,
		                 WIDTH);
		Disque::dessine(vertex[i], 5, 0xFFFFFFFF, matrice, WIDTH);
	}

	const auto rgba = matriceVersRgba(matrice);
	write_bmp_from_rgba_matrix(rgba.data(), WIDTH, HEIGHT, "etoile.bmp");
}
