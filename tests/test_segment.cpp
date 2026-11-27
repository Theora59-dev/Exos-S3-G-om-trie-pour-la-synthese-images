/*
 * TestSegment.cpp
 *
 *  Created on: 21 nov. 2025
 *      Author: Dom
 */

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// #include <OutilsCreationImage.h>
#include <bmp_image_manager.h>
#include <segment.h>
#include <vecteur_2d.h>

using namespace std;

int main() {
	const int HAUTEUR = 350; // nombre de lignes de l'image
	const int LARGEUR = 400; // nombre de colonnes de l'image

	unsigned long matrice[HAUTEUR][LARGEUR];

	unsigned long bleu = 0x0000FFFF;
	unsigned long rouge = 0xFF0000FF;
	constexpr unsigned long monarque = 0xFE8D03FF;

	int m = HAUTEUR - 1; // n° de la dernière ligne
	int n = LARGEUR - 1; // n° de la dernière colonne

	int i, j;

	for (i = 0; i <= m; ++i)
		for (j = 0; j <= n; ++j)
			matrice[i][j] = bleu;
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

	std::vector<uint8_t> rgba(static_cast<std::size_t>(LARGEUR) * HAUTEUR * 4);
	for (int i = 0; i < HAUTEUR; ++i)
		for (int j = 0; j < LARGEUR; ++j) {
			const uint32_t pixel = static_cast<uint32_t>(matrice[i][j]);
			const std::size_t k = (static_cast<std::size_t>(i) * LARGEUR + j) * 4;
			rgba[k + 0] = (pixel >> 24) & 0xFF; // R
			rgba[k + 1] = (pixel >> 16) & 0xFF; // G
			rgba[k + 2] = (pixel >> 8) & 0xFF;  // B
			rgba[k + 3] = pixel & 0xFF;         // A
		}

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
