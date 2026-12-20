#pragma once

#include "canvas.h"
#include "outils/colors.h"
#include "outils/utils.h"
#include <aliases.h>
#include <cstdio>
#include <dessin/polygone.h>
#include <dessin/segment.h>
#include <iostream>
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
	Color couleur_contour;
	Color couleur_remplissage;
	Color couleur_point_externe;
	Color couleur_point_interne;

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
	void dessine_contour(Canvas &canvas) const {
		for (int i = 0; i < nombre_sommets; ++i)
			Segment::dessine(tableau_sommets[i], tableau_sommets[(i + 1) % nombre_sommets],
			                 epaisseur_contour_pixels, couleur_contour, canvas);
	}

	void dessine_remplissage(Canvas &canvas) const {
		for (int y = 0; y < canvas.get_height(); ++y)
			for (int x = 0; x < canvas.get_width(); ++x)
				if (pixel_appartient(x, y))
					canvas.set_pixel(x, y, couleur_remplissage);
	}

	double calcule_polygone_etoile_puissance_point(double &s, double &t,
	                                               Vecteur2D &current_pixel) const {
		for (int i = 0; i < this->nombre_sommets; i++) {
			if (Utils::inter_demi_droite_segment(
			        this->position_centre, current_pixel, this->tableau_sommets[i],
			        this->tableau_sommets[(i + 1) % nombre_sommets], s, t)) {
				break;
			}
		}
		return 1 / s;
	}
	void dessine_remplissage_avec_dégradé(Canvas &canvas, Vecteur2D vertex, Color color1,
	                                      Color color2, double gradient_scale = 0.5) const {
		double taux;
		double s, t = 0;

		for (int y = 0; y < canvas.get_height(); ++y)
			for (int x = 0; x < canvas.get_width(); ++x)
				if (pixel_appartient(x, y)) {
					Vecteur2D current(x, y);
					taux = calcule_polygone_etoile_puissance_point(s, t, current);
					canvas.set_pixel(x, y,
					                 Color::interpolate_color(color1, color2, pow(taux, 1.5)));
				}
	}

	void dessine_points(Canvas &canvas) const {
		for (int i = 0; i < nombre_sommets; ++i) {
			Color couleur = (i % 2 == 0) ? couleur_point_externe : couleur_point_interne;
			Disque::dessine(tableau_sommets[i], rayon_points_pixels, couleur, canvas);
		}
	}

	void dessine(Canvas &canvas) const {
		if (afficher_remplissage)
			dessine_remplissage(canvas);
		if (afficher_contour)
			dessine_contour(canvas);
		if (afficher_points)
			dessine_points(canvas);
	}

	// Réglages
	void set_options(bool afficher_contour, bool afficher_remplissage, bool afficher_points);
	void set_color(Color couleur_contour, Color couleur_remplissage, Color couleur_point_interne,
	               Color couleur_point_externe);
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
