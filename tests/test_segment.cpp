/*
 * TestSegment.cpp
 *
 *  Created on: 21 nov. 2025
 *      Author: Dom
 */

#include <iostream>
#include <string>

// #include <OutilsCreationImage.h>
#include <bmp_image_manager.h>
#include <dessin/segment.h>
#include <matrice_rgba.h>
#include <outils/vecteur_2d.h>

using namespace std;

int main() {
	const int HAUTEUR = 350; // nombre de lignes de l'image
	const int LARGEUR = 400; // nombre de colonnes de l'image

	unsigned long matrice[HAUTEUR][LARGEUR];

	unsigned long blanc = 0xFFFFFFFF;
	unsigned long rouge = 0xFF0000FF;
	constexpr unsigned long monarque = 0xFE8D03FF;

	int m = HAUTEUR - 1; // n° de la dernière ligne
	int n = LARGEUR - 1; // n° de la dernière colonne

	int i, j;

	for (i = 0; i <= m; ++i)
		for (j = 0; j <= n; ++j)
			matrice[i][j] = blanc;

	{
		Vecteur2D A1(100, 80), A2(250, 63);
		int epaisseur = 4;
		Segment::dessine(A1, A2, epaisseur, rouge, matrice, HAUTEUR);
	}

	{
		Vecteur2D A1(150, 80), A2(250, 250);
		int epaisseur = 4;
		Segment::dessine(A1, A2, epaisseur, monarque, matrice, HAUTEUR);
	}

	const auto rgba = matriceVersRgba(matrice);
	write_bmp_from_rgba_matrix(rgba.data(), LARGEUR, HAUTEUR, "image.bmp");

	cout << "image créée" << endl;

	/*template <int NOMBRE_COLONNES>
	static void creeImage( const string & nomFichierImage, const unsigned long
	(*pixels)[NOMBRE_COLONNES], const unsigned long nombreLignes, const unsigned long
	densiteHorizontale = 100, const unsigned long densiteVerticale = 100)
	 * */

	/*template <int NOMBRE_COLONNES>
	static void dessine( const Vecteur2D & A1, const Vecteur2D & A2, const int epaisseur, const
	unsigned long couleur, unsigned long matrice[][NOMBRE_COLONNES], const int nombreLignes)*/

	return 0;
}
