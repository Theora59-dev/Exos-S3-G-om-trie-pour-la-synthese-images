#include "outils/colors.h"
#include <aliases.h>
#include <bmp_image_manager.h>
#include <dessin/disque.h>
#include <dessin/etoile.h>
#include <dessin/segment.h>
#include <iostream>
#include <matrice_rgba.h>
#include <outils/utils.h>
#include <outils/vecteur_2d.h>

using namespace std;

int main() {
	constexpr i32 WIDTH = 500;
	constexpr i32 HEIGHT = 500;

	unsigned long matrice[HEIGHT][WIDTH];

	const Vecteur2D centre = Vecteur2D(WIDTH * 0.5, HEIGHT * 0.5);

	for (i32 i = 0; i < HEIGHT; ++i)
		for (i32 j = 0; j < WIDTH; ++j)
			matrice[i][j] = 0x000000FF;

	Etoile etoile(centre, 5, 200);
	etoile.set_epaisseurs(5, 5);

	etoile.set_options(true, false, true);
	etoile.set_color(Color::yellow().to_rgba(), Color::red().to_rgba(), Color::white().to_rgba(),
	                 Color::gray().to_rgba());
	etoile.dessine_remplissage_avec_dégradé(matrice, HEIGHT, etoile.position_centre,
	                                        Color::red().to_rgba(), Color::yellow().to_rgba(), 0.9);
	etoile.dessine(matrice, HEIGHT);

	const auto rgba = matriceVersRgba(matrice);
	if (write_bmp_from_rgba_matrix(rgba.data(), WIDTH, HEIGHT, "etoile_new.bmp") != 0) {
		std::cerr << "echec creation du BMP" << std::endl;
		return 1;
	}

	std::cout << "image creee : etoile_new.bmp" << std::endl;
	return 0;
}

// i32 main(void) {
// 	const i32 WIDTH = 500;
// 	const i32 HEIGHT = 500;
// 	const double PI = 3.14159265358979323846;
//
// 	unsigned long matrice[HEIGHT][WIDTH];
//
// 	for (i32 i = 0; i < HEIGHT; ++i)
// 		for (i32 j = 0; j < WIDTH; ++j)
// 			matrice[i][j] = 0x000000FF;
//
// 	const i32 nb_sommet = 5;
// 	const double rot = 2 * PI / nb_sommet;
// 	const i32 star_radius = 200;
// 	const i32 nb_poi32 = 2 * nb_sommet;
// 	Vecteur2D vertex[nb_poi32];
//
// 	Vecteur2D center = Vecteur2D(WIDTH * 0.5, HEIGHT * 0.5);
// 	i32 star_second_radius = 0.5 * star_radius;
//
// 	Vecteur2D dir_i32 = Vecteur2D::creePolaire(-PI / 2 + PI / nb_sommet);
// 	const Vecteur2D step = Vecteur2D::creePolaire(rot);
// 	const Vecteur2D demi_step = Vecteur2D::creePolaire(-rot / 2);
//
// 	for (i32 i = 0; i < nb_sommet; ++i) {
// 		Vecteur2D poi32 = center + dir_i32 * star_radius; // On ne touche plus à rien
// 		dir_i32 = dir_i32 ^ step;                         // On ne touche plus à rien
//
// 		i32 x = (i32)poi32.x;
// 		i32 y = (i32)poi32.y;
//
// 		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
// 			vertex[i * 2] = Vecteur2D(x, y);
// 			matrice[y][x] = 0xFFFFFFFF;
// 		}
// 		// Poi32s externes
// 		poi32 = center + (dir_i32 ^ demi_step) * star_second_radius;
//
// 		x = (i32)(poi32.x);
// 		y = (i32)(poi32.y);
//
// 		if (0 <= x && x < WIDTH && 0 <= y && y < HEIGHT) {
// 			vertex[i * 2 + 1] = Vecteur2D(x, y);
// 			matrice[y][x] = 0xFF00FFFF;
// 		}
// 	}
//
// 	Vecteur2D tableau_segments[nb_poi32][2];
//
// 	for (i32 i = 0; i < nb_poi32; i++) {
// 		cout << vertex[i] << endl;
// 		tableau_segments[i][0] = vertex[i];
// 		tableau_segments[i][1] = vertex[(i + 1) % nb_poi32];
// 	}
//
// 	// Remplissage de l'étoile
// 	double angleCapable;
// 	for (i32 x = 0; x < WIDTH; x++) {
// 		for (i32 y = 0; y < HEIGHT; y++) {
// 			for (i32 i = 0; i < nb_poi32; i++) {
// 				angleCapable = Utils::angleCapable(Vecteur2D(x, y), vertex, nb_poi32 - 1);
// 				if (angleCapable >= 2 * PI - Utils::epsilon ||
// 				    angleCapable <= -2 * PI + Utils::epsilon) {
// 					Disque::dessine(Vecteur2D(x, y), 1, 0xFFFF00FF, matrice, WIDTH);
// 				} else {
// 					Disque::dessine(Vecteur2D(x, y), 1, 0xAA0000FF, matrice, WIDTH);
// 				}
// 			}
// 		}
// 	}
//
// 	// Contour de l'étoile
// 	for (i32 i = 0; i < nb_poi32; i++) {
// 		Segment::dessine(tableau_segments[i][0], tableau_segments[i][1], 5, 0xFFFF00FF, matrice,
// 		                 WIDTH);
// 		Disque::dessine(vertex[i], 5, 0xFFFFFFFF, matrice, WIDTH);
// 	}
//
// 	const auto rgba = matriceVersRgba(matrice);
// 	write_bmp_from_rgba_matrix(rgba.data(), WIDTH, HEIGHT, "etoile.bmp");
// }
