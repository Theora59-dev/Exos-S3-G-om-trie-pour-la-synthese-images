#include "outils/utils.h"
#include "outils/vecteur_2d.h"
class Polygone {
  public:
	Vecteur2D *tableau_sommets = NULL;
	int nombre_sommets = 0;

	void libere_sommets() {
		delete[] tableau_sommets;
		tableau_sommets = NULL;
		nombre_sommets = 0;
	}
	Polygone() : nombre_sommets(0), tableau_sommets(NULL) {}

	bool pixel_appartient(int x, int y) const {
		if (tableau_sommets == NULL || nombre_sommets < 3)
			return false;

		double angle = Utils::angleCapable(Vecteur2D(x, y), tableau_sommets, nombre_sommets - 1);
		// return angle >= 2 * Utils::PI - Utils::epsilon || angle <= -2 * Utils::PI +
		// Utils::epsilon;
		return angle > Utils::PI;
	}
};
