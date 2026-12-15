#pragma once

#include <aliases.h>
#include <dessin/segment.h>
#include <outils/vecteur_2d.h>

class Etoile {
  public:
	// Géométrie
	Vecteur2D position_centre;
	int nombre_branches;
	double rayon_externe_pixels;
	double ratio_rayon_interne;  // rayon interne = rayon externe * ratio
	double angle_depart_radians; // -PI / 2 : une branche pointe vers le haut

	// Sommets externe, interne, externe, interne 1 fois sur 2
	Vecteur2D *tableau_sommets;
	int nombre_sommets; // = 2 * nombre_branches

	// Options d'affichage
	bool afficher_contour;
	bool afficher_remplissage;
	bool afficher_points;

	// Épaisseurs
	int epaisseur_contour_pixels;
	int rayon_points_pixels;

	// Couleurs
	unsigned long couleur_contour;
	unsigned long couleur_remplissage;
	unsigned long couleur_point_externe;
	unsigned long couleur_point_interne;

	// Construction / destruction
	Etoile();
	Etoile(const Vecteur2D &position_centre, int nombre_branches, double rayon_externe_pixels,
	       double ratio_rayon_interne = 0.5, bool afficher_contour = true,
	       bool afficher_remplissage = true, bool afficher_points = true);
	~Etoile();

	// Calcul
	void calcule_sommets();
	void libere_sommets();
	double calcule_rayon_interne() const;
	bool pixel_appartient(int x, int y) const;

	// Dessin
	template <int NOMBRE_COLONNES>
	void dessine_contour(unsigned long matrice[][NOMBRE_COLONNES], int hauteur) const {
		for (int i = 0; i < nombre_sommets; ++i)
			Segment::dessine<NOMBRE_COLONNES>(
			    tableau_sommets[i], tableau_sommets[(i + 1) % nombre_sommets],
			    epaisseur_contour_pixels, couleur_contour, matrice, hauteur);
	}

	template <int NOMBRE_COLONNES>
	void dessine_remplissage(unsigned long matrice[][NOMBRE_COLONNES], int hauteur) const {
		for (int y = 0; y < hauteur; ++y)
			for (int x = 0; x < NOMBRE_COLONNES; ++x)
				if (pixel_appartient(x, y))
					matrice[y][x] = couleur_remplissage;
	}

	template <int NOMBRE_COLONNES>
	void dessine_points(unsigned long matrice[][NOMBRE_COLONNES], int hauteur) const {
		for (int i = 0; i < nombre_sommets; ++i) {
			unsigned long couleur = (i % 2 == 0) ? couleur_point_externe : couleur_point_interne;
			Disque::dessine<NOMBRE_COLONNES>(tableau_sommets[i], rayon_points_pixels, couleur,
			                                 matrice, hauteur);
		}
	}

	template <int NOMBRE_COLONNES>
	void dessine(unsigned long matrice[][NOMBRE_COLONNES], int hauteur) const {
		if (afficher_remplissage)
			dessine_remplissage<NOMBRE_COLONNES>(matrice, hauteur);
		if (afficher_contour)
			dessine_contour<NOMBRE_COLONNES>(matrice, hauteur);
		if (afficher_points)
			dessine_points<NOMBRE_COLONNES>(matrice, hauteur);
	}

	// Réglages
	void set_options(bool afficher_contour, bool afficher_remplissage, bool afficher_points);
	void set_color(u64 couleur_contour, u64 couleur_remplissage, u64 couleur_point_interne,
	               u64 couleur_point_externe);
	void set_epaisseurs(int epaisseur_contour_pixels, int rayon_points_pixels);
};
