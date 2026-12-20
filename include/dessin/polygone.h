#include "outils/utils.h"
#include "outils/vecteur_2d.h"
#include <cassert>
#include <cmath>
class Polygone {
  public:
	Vecteur2D *tableau_sommets = NULL;
	int nombre_sommets = 0;

	/// Boîte englobante (AABB). AA > BB (inf/-inf) tant qu'elle n'a pas été calculée.
	Vecteur2D AA = Vecteur2D(INFINITY, INFINITY);
	Vecteur2D BB = Vecteur2D(-INFINITY, -INFINITY);

	void libere_sommets() {
		delete[] tableau_sommets;
		tableau_sommets = NULL;
		nombre_sommets = 0;
		AA = Vecteur2D(INFINITY, INFINITY);
		BB = Vecteur2D(-INFINITY, -INFINITY);
	}
	Polygone() : tableau_sommets(NULL) {}
	Polygone(int nb_sommet) { this->nombre_sommets = nb_sommet; }

	bool pixel_appartient(int x, int y) const {
		if (tableau_sommets == NULL || nombre_sommets < 3)
			return false;

		// Check de l'AABB
		if (AA.x <= BB.x && AA.y <= BB.y && (x < AA.x || x > BB.x || y < AA.y || y > BB.y))
			return false;

		double angle = Utils::angleCapable(Vecteur2D(x, y), tableau_sommets, nombre_sommets - 1);
		// return angle >= 2 * Utils::PI - Utils::epsilon || angle <= -2 * Utils::PI +
		// Utils::epsilon;
		return abs(angle) > Utils::PI;
	}

	void calculate_AABB() {
		assert(nombre_sommets != 0 || tableau_sommets == NULL);
		double min_x = INFINITY;
		double max_x = -INFINITY;
		double min_y = INFINITY;
		double max_y = -INFINITY;
		for (int i = 0; i < nombre_sommets; i++) {
			min_x = fmin(min_x, tableau_sommets[i].x);
			max_x = fmax(max_x, tableau_sommets[i].x);
			min_y = fmin(min_y, tableau_sommets[i].y);
			max_y = fmax(max_y, tableau_sommets[i].y);
		}
		this->AA = Vecteur2D(min_x, min_y);
		this->BB = Vecteur2D(max_x, max_y);
	}

	const Vecteur2D get_AA() const { return AA; }
	const Vecteur2D get_BB() const { return BB; }
};
