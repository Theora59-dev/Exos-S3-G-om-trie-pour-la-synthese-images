#include "bmp_image_manager.h"
#include "outils/colors.h"
#include "outils/type.h"
#include "outils/utils.h"
#include <cmath>
#include <cstdio>
#include <dessin/etoile.h>
#include <iostream>
#include <outils/vecteur_2d.h>
#include <sys/types.h>

using namespace std;

int main(void) {
	const i32 WIDTH = 500;
	const i32 HEIGHT = 500;

	Canvas canvas(WIDTH, HEIGHT);

	const i32 NB_BRANCHE_ETOILE = 9;
	const double RATIO_GRAND_PETIT_RAYON = 2.1;
	const double RATIO_GRAND_PETIT_RAYON_INVERSE = 1.0 / RATIO_GRAND_PETIT_RAYON;
	const double RATIO_AGGRANDISSEMENT_PROCHAINE_ETOILE = 2.2;
	const i32 RAYON_EXTERNE_PIXEL = canvas.get_height() / 100; // Rayon de l'étoile la plus petite
	const i32 NB_ETOILE_TOTAL = 5;
	const i32 EPAISSEUR_TRAIT = 2;
	constexpr double ROTATION_REGULIERE = Utils::PI / 7;
	Color white = Color(255, 255, 255, 255);
	Color black = Color(0, 0, 0, 255);

	// Partie Conctruction géométrique
	Vecteur2D position_centre = Vecteur2D(canvas.get_width() * 0.5, canvas.get_height() * 0.5);

	Etoile etoile_base =
	    Etoile(position_centre, NB_BRANCHE_ETOILE, RAYON_EXTERNE_PIXEL * RATIO_GRAND_PETIT_RAYON);
	etoile_base.set_ratio_int_ext(RATIO_GRAND_PETIT_RAYON_INVERSE);

	Etoile etoiles[NB_ETOILE_TOTAL];
	// Partie clean du canvas
	for (int x = 0; x < canvas.get_width(); x++)
		for (int y = 0; y < canvas.get_height(); y++)
			canvas.set_pixel(x, y, white.to_rgba());

	for (int numero_etoile = 0; numero_etoile < NB_ETOILE_TOTAL; numero_etoile++) {
		Etoile etoile_courante = Etoile(&etoile_base);
		cout << "Numéro " << numero_etoile << ": " + etoile_courante.toString() << endl;

		etoile_courante.homothétie_de(pow(RATIO_AGGRANDISSEMENT_PROCHAINE_ETOILE, numero_etoile));
		etoile_courante.rotation_de(ROTATION_REGULIERE * numero_etoile);

		// Partie dessin

		etoile_courante.set_color(black.to_rgba(), white.to_rgba(), white.to_rgba(),
		                          white.to_rgba());
		etoile_courante.set_epaisseurs(EPAISSEUR_TRAIT, 1);
		etoile_courante.set_options(true, false, false);
		etoile_courante.dessine(canvas);
	}

	const auto rgba = canvas.to_rgba();
	if (write_bmp_from_rgba_matrix(rgba.data(), canvas.get_width(), canvas.get_height(),
	                               "Etoile CC1.bmp") == 0) {
		cout << "Image générée" << endl;
	}
}
