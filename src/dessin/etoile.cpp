#include "dessin/etoile.h"
#include <aliases.h>
#include <dessin/disque.h>
#include <dessin/etoile.h>
#include <dessin/segment.h>
#include <outils/utils.h>

Etoile::Etoile() // Trucs de base:
    : position_centre(0, 0), nombre_branches(5), rayon_externe_pixels(100),
      ratio_rayon_interne(0.5), angle_depart_radians(-Utils::PI / 2), tableau_sommets(NULL),
      nombre_sommets(0), afficher_contour(true), afficher_remplissage(true), afficher_points(true),
      epaisseur_contour_pixels(5), rayon_points_pixels(5), couleur_contour(0xFFFF00FF),
      couleur_remplissage(0xFFFF00FF), couleur_point_externe(0xFFFFFFFF),
      couleur_point_interne(0xFF00FFFF) {
	calcule_sommets();
}

Etoile::Etoile(const Etoile *e) {
	*this = *e;
	this->tableau_sommets = new Vecteur2D[this->nombre_sommets];
	for (int i = 0; i < this->nombre_sommets; i++) {
		this->tableau_sommets[i] = e->tableau_sommets[i];
	}
	this->calcule_sommets();
}

Etoile::Etoile(const Vecteur2D &position_centre, int nombre_branches, double rayon_externe_pixels,
               double ratio_rayon_interne, bool afficher_contour, bool afficher_remplissage,
               bool afficher_points)
    : Etoile() {
	this->position_centre = position_centre;
	this->nombre_branches = nombre_branches;
	this->rayon_externe_pixels = rayon_externe_pixels;
	this->ratio_rayon_interne = ratio_rayon_interne;
	this->afficher_contour = afficher_contour;
	this->afficher_remplissage = afficher_remplissage;
	this->afficher_points = afficher_points;
	calcule_sommets();
}

void Etoile::libere_sommets() {
	delete[] tableau_sommets;
	tableau_sommets = NULL;
	nombre_sommets = 0;
}

double Etoile::calcule_rayon_interne() const { return rayon_externe_pixels * ratio_rayon_interne; }

void Etoile::calcule_sommets() {
	libere_sommets();
	if (nombre_branches < 2)
		return;

	nombre_sommets = 2 * nombre_branches;
	tableau_sommets = new Vecteur2D[nombre_sommets];

	const double rotation = 2 * Utils::PI / nombre_branches;
	const Vecteur2D pas = Vecteur2D::creePolaire(rotation);
	const Vecteur2D demi_pas = Vecteur2D::creePolaire(-rotation / 2);
	const double rayon_interne = calcule_rayon_interne();
	Vecteur2D direction =
	    Vecteur2D::creePolaire(angle_depart_radians + Utils::PI / nombre_branches);

	for (int i = 0; i < nombre_branches; ++i) {
		Vecteur2D point_externe = position_centre + direction * rayon_externe_pixels;
		direction = direction ^ pas;
		Vecteur2D point_interne = position_centre + (direction ^ demi_pas) * rayon_interne;

		tableau_sommets[i * 2] = Vecteur2D((int)point_externe.x, (int)point_externe.y);
		tableau_sommets[i * 2 + 1] = Vecteur2D((int)point_interne.x, (int)point_interne.y);
	}
}

bool Etoile::pixel_appartient(int x, int y) const {
	if (tableau_sommets == NULL || nombre_sommets < 3)
		return false;
	double angle = Utils::angleCapable(Vecteur2D(x, y), tableau_sommets, nombre_sommets - 1);
	return angle >= 2 * Utils::PI - Utils::epsilon || angle <= -2 * Utils::PI + Utils::epsilon;
}

void Etoile::set_options(bool afficher_contour, bool afficher_remplissage, bool afficher_points) {
	this->afficher_contour = afficher_contour;
	this->afficher_remplissage = afficher_remplissage;
	this->afficher_points = afficher_points;
}

void Etoile::set_color(u64 couleur_contour, u64 couleur_remplissage, u64 couleur_point_interne,
                       u64 couleur_point_externe) {
	this->couleur_contour = couleur_contour;
	this->couleur_remplissage = couleur_remplissage;
	this->couleur_point_interne = couleur_point_interne;
	this->couleur_point_externe = couleur_point_externe;
}

void Etoile::set_epaisseurs(int epaisseur_contour_pixels, int rayon_points_pixels) {
	this->epaisseur_contour_pixels = epaisseur_contour_pixels;
	this->rayon_points_pixels = rayon_points_pixels;
}
