#pragma once

#include "outils/colors.h"
#include "outils/utils.h"
#include <aliases.h>
#include <dessin/polygone.h>
#include <dessin/segment.h>
#include <ostream>
#include <outils/vecteur_2d.h>
#include <sstream>
#include <string>
#include <sys/types.h>

class Etoile : public Polygone {
  public:
	// Géométrie
	Vecteur2D position_centre;
	int nombre_branches;
	double rayon_externe_pixels;
	double ratio_rayon_interne;  // rayon interne = rayon externe * ratio
	double angle_depart_radians; // -PI / 2 : une branche pointe vers le haut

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
	Etoile(const Etoile *e);
	Etoile(const Vecteur2D &position_centre, int nombre_branches, double rayon_externe_pixels,
	       double ratio_rayon_interne = 0.5, bool afficher_contour = true,
	       bool afficher_remplissage = true, bool afficher_points = true);
	// ~Etoile();

	// Calcul
	void calcule_sommets();
	double calcule_rayon_interne() const;
	// Setter classique
	void set_base_angle_rad(const double angle) {
		this->angle_depart_radians = angle;
		calcule_sommets();
	}
	void set_ratio_int_ext(const double ratio) {
		this->ratio_rayon_interne = ratio;
		calcule_sommets();
	}

	// Transformations
	void rotation_de(const double angle) {
		this->angle_depart_radians += angle;
		calcule_sommets();
	}
	void homothétie_de(const double ratio) {
		this->rayon_externe_pixels *= ratio;
		calcule_sommets();
	}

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
	void dessine_remplissage_avec_dégradé(unsigned long matrice[][NOMBRE_COLONNES], int hauteur,
	                                      Vecteur2D vertex, ulong color1, ulong color2,
	                                      double gradient_scale = 0.5) const {
		double distance;
		double t;
		for (int y = 0; y < hauteur; ++y)
			for (int x = 0; x < NOMBRE_COLONNES; ++x)
				if (pixel_appartient(x, y)) {
					distance = (vertex - Vecteur2D(x, y)).norme();
					t = (rayon_externe_pixels > 0 ? distance / rayon_externe_pixels : 0.0) *
					    gradient_scale;
					matrice[y][x] = Color::interpolate_color(color1, color2, t);
				}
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
	template <typename T>
	static auto smartCppPrintValue(std::ostream &out, const T &value, int)
	    -> decltype(out << value) {
		return out << value;
	}
	template <typename T>
	static std::ostream &smartCppPrintValue(std::ostream &out, const T &, long) {
		return out << "<unprintable>";
	}
	template <typename T>
	static std::ostream &smartCppPrintValue(std::ostream &out, const T &value) {
		return smartCppPrintValue(out, value, 0);
	}

	std::string toString() const {
		std::ostringstream out;
		out << "Etoile{";
		out << "position_centre=";
		smartCppPrintValue(out, position_centre);
		out << ", nombre_branches=" << nombre_branches;
		out << ", rayon_externe_pixels=" << rayon_externe_pixels;
		out << ", ratio_rayon_interne=" << ratio_rayon_interne;
		out << ", angle_depart_radians=" << angle_depart_radians;
		out << ", tableau_sommets=" << tableau_sommets;
		out << ", nombre_sommets=" << nombre_sommets;
		// out << ", afficher_contour=" << afficher_contour;
		// out << ", afficher_remplissage=" << afficher_remplissage;
		// out << ", afficher_points=" << afficher_points;
		out << ", epaisseur_contour_pixels=" << epaisseur_contour_pixels;
		out << ", rayon_points_pixels=" << rayon_points_pixels;
		// out << ", couleur_contour=" << couleur_contour;
		// out << ", couleur_remplissage=" << couleur_remplissage;
		// out << ", couleur_point_externe=" << couleur_point_externe;
		// out << ", couleur_point_interne=" << couleur_point_interne;
		out << "}";
		return out.str();
	}
};
