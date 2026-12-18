/*
 * Disque.h
 *
 *  Created on: 22 oct. 2025
 *      Author: Dom
 */
#pragma once

#include "canvas.h"
#include "outils/colors.h"
#include <outils/vecteur_2d.h>

using namespace std;

class Disque {
  public:
	// appartient

	/**
	 * TACHE : dessine sur matrice le disque D de centre centre et de rayon rayon. D est peint avec
	 * la couleur unie couleur Toutes les coordonnées sont dans le repère image
	 *
	 *
	 *
	 * */
	static void dessine(const Vecteur2D &centre, const double &rayon, const Color couleur,
	                    Canvas &canvas) {
		double r2 = rayon * rayon;
		Vecteur2D diago(rayon, rayon);
		Vecteur2D coinBD = centre + diago;
		Vecteur2D coinHG = centre - diago;
		// cerr<<"coinHG = " << coinHG << ", coinBD = " << coinBD << endl;
		int m = canvas.get_height() - 1;
		int n = canvas.get_width() - 1;

		int iMin = max<double>(0.0, coinHG.y);
		int iMax = min<double>(m, coinBD.y);

		int jMin = max<double>(0.0, coinHG.x);
		int jMax = min<double>(n, coinBD.x);
		// cerr<<"iMin = " << iMin <<", iMax = " << iMax <<", jMin = " << jMin <<", jMax = " << jMax
		// << endl;
		int i, j;

		for (i = iMin; i <= iMax; ++i)
			for (j = jMin; j <= jMax; ++j) {
				Vecteur2D p(j, i);
				double d2 = (p - centre).scalaire(p - centre);

				if (d2 <= r2)
					canvas.set_pixel(j, i, couleur);
			}
	}

	/**
	 * TACHE : dessine sur matrice le disque D de centre centre et de rayon rayon. D est peint avec
	 * un bord. Le bord a une épaisseur épaisseur et il est peint avec la couleur couleurBord.
	 * L'intérieur du disque est peint avec la couleur couleurCoeur
	 * Toutes les coordonnées sont dans le repère image
	 *
	 *
	 *
	 * */
	static void dessine(const Vecteur2D &centre, const double &rayon, const double &epaisseurBord,
	                    const unsigned long couleurCoeur, const unsigned long couleurBord,
	                    Canvas &canvas) {
		double rayonCoeur = rayon - epaisseurBord;

		dessine(centre, rayon, couleurBord, canvas);
		dessine(centre, rayonCoeur, couleurCoeur, canvas);
	}
};
